/*
 * External scanner for tree-sitter-lcl.
 *
 * Mirrors the word scanner in Lcl's lcl-scan.c for the pieces that a
 * regular-expression lexer cannot express.  Tokens owned here:
 *
 *   bare_word       literal text up to whitespace, `;`, newline, or one
 *                   of `[ ] { } ( ) "`, or a `$` that starts a
 *                   substitution (`$` followed by a name-start char or
 *                   `{`).  A `$` followed by anything else is literal
 *                   text, as are `\`-escaped characters, and `@`, `,`
 *                   and `#` after the first character.
 *   number          a bare word whose whole text matches Lcl's numeric
 *                   literal grammar (typed at compile time).
 *   string_content  literal runs inside "...": everything up to `"`,
 *                   `\`, `[`, or a substitution-starting `$`.
 *   braced_literal  a whole `{...}` word whose contents cannot be Lcl
 *                   code: unbalanced `[`, `(` or `"`, a stray `]` or
 *                   `)`, a malformed `${...}`, a bare qualified `$a::b`,
 *                   or a bare `@`.  Lcl compiles every brace word
 *                   speculatively and keeps it as text when that
 *                   fails; this reproduces the decision so regexes,
 *                   shell snippets and error-message literals stay
 *                   opaque while proc bodies parse as statements.
 *   comment         `;;` to end of line -- except that inside a brace
 *                   or bracket word the comment also ends at the
 *                   delimiter that closes the word, because Lcl finds
 *                   the word's extent (counting nested delimiters,
 *                   comments included) before it ever sees the comment.
 *   { } [ ] ( ) #{ "
 *                   the delimiters, lexed here so the scanner can keep
 *                   a stack of enclosing contexts for the comment and
 *                   string rules above.
 *
 * The brace extent (nesting depth + backslash escapes) and the balance
 * checks are ports of skip_brace_literal / skip_balanced / skip_dquote
 * in lcl-scan.c; the `${...}` grammar is a port of lcl-name.c.
 */

#include "tree_sitter/parser.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum TokenType {
  BARE_WORD,
  NUMBER,
  STRING_CONTENT,
  BRACED_LITERAL,
  COMMENT,
  LBRACE,
  RBRACE,
  LBRACKET,
  RBRACKET,
  LPAREN,
  RPAREN,
  HASH_LBRACE,
  DQUOTE,
};

enum Context {
  CTX_NONE = 0,
  CTX_BRACE,   /* { ... }  statements */
  CTX_DICT,    /* #{ ... } */
  CTX_BRACKET, /* [ ... ] */
  CTX_PAREN,   /* ( ... ) */
  CTX_STRING,  /* " ... " */
};

/* Deepest alternating-delimiter nesting the balance checker follows
 * before giving up (and treating the brace word as a literal). */
#define MAX_NEST 128

/* Context stack capacity; two bytes per level must fit the
 * serialization buffer with room for the header. */
#define MAX_DEPTH 400

typedef struct {
  uint8_t ctx[MAX_DEPTH];
  /* Per level: delimiters of the level's own kind seen inside comments
   * that are still unclosed (`{` in a comment inside a brace word), so
   * a later `}` in a comment closes that instead of the word. */
  uint8_t extra[MAX_DEPTH];
  uint16_t depth;
  uint16_t overflow; /* pushes beyond MAX_DEPTH */
  char *buf;
  size_t len;
  size_t cap;
} Scanner;

/* ---- character classes --------------------------------------------- */

static bool is_name_start(int32_t c) {
  return c == '_' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static bool is_name_char(int32_t c) {
  return is_name_start(c) || (c >= '0' && c <= '9');
}

static bool is_ref_char(int32_t c) {
  return is_name_char(c) || c == '-' || c == '?' || c == '!';
}

static bool is_hws(int32_t c) { return c == ' ' || c == '\t' || c == '\r'; }

static bool is_word_delim(int32_t c) {
  return is_hws(c) || c == '\n' || c == ';';
}

static bool starts_substitution(int32_t c) {
  return is_name_start(c) || c == '{';
}

static void advance(TSLexer *lexer) { lexer->advance(lexer, false); }
static void skip(TSLexer *lexer) { lexer->advance(lexer, true); }

/* ---- context stack -------------------------------------------------- */

static void push_ctx(Scanner *s, uint8_t ctx) {
  if (s->overflow > 0 || s->depth >= MAX_DEPTH) {
    s->overflow++;
    return;
  }

  s->ctx[s->depth] = ctx;
  s->extra[s->depth] = 0;
  s->depth++;
}

static void pop_ctx(Scanner *s) {
  if (s->overflow > 0) {
    s->overflow--;
  } else if (s->depth > 0) {
    s->depth--;
  }
}

static uint8_t top_ctx(const Scanner *s) {
  if (s->overflow > 0 || s->depth == 0) {
    return CTX_NONE;
  }

  return s->ctx[s->depth - 1];
}

static uint8_t *top_extra(Scanner *s) {
  return (s->overflow == 0 && s->depth > 0) ? &s->extra[s->depth - 1] : NULL;
}

/* ---- brace-content buffer ------------------------------------------ */

static bool buf_push(Scanner *s, char c) {
  if (s->len == s->cap) {
    size_t cap = s->cap ? s->cap * 2 : 256;
    char *nb = (char *)realloc(s->buf, cap);

    if (!nb) {
      return false;
    }

    s->buf = nb;
    s->cap = cap;
  }

  s->buf[s->len++] = c;
  return true;
}

/* Copy the contents of a brace literal (opening `{` already consumed)
 * into the buffer, stopping after the matching `}`.  Returns false at
 * EOF without a match. */
static bool read_brace_literal(Scanner *s, TSLexer *lexer) {
  long depth = 1;

  s->len = 0;

  while (!lexer->eof(lexer)) {
    int32_t c = lexer->lookahead;
    advance(lexer);

    if (c == '\\') {
      if (!buf_push(s, '\\')) {
        return false;
      }

      if (!lexer->eof(lexer)) {
        int32_t e = lexer->lookahead;
        advance(lexer);

        if (!buf_push(s, e < 128 ? (char)e : 'x')) {
          return false;
        }
      }

      continue;
    }

    if (c == '{') {
      depth++;
    } else if (c == '}') {
      depth--;

      if (depth == 0) {
        return true;
      }
    }

    if (!buf_push(s, c < 128 ? (char)c : 'x')) {
      return false;
    }
  }

  return false;
}

/* ---- substitution grammar (port of lcl-name.c) --------------------- */

/* Contents of `${...}`: optional leading `::`, then segments of
 * [A-Za-z_][A-Za-z0-9_?!-]* joined by `::`. */
static bool ref_is_valid(const char *s, size_t n) {
  size_t i = 0;

  if (n == 0) {
    return false;
  }

  if (n >= 2 && s[0] == ':' && s[1] == ':') {
    i = 2;
  }

  for (;;) {
    if (i >= n || !is_name_start((unsigned char)s[i])) {
      return false;
    }

    i++;

    while (i < n && is_ref_char((unsigned char)s[i])) {
      i++;
    }

    if (i == n) {
      return true;
    }

    if (i + 1 < n && s[i] == ':' && s[i + 1] == ':') {
      i += 2;
      continue;
    }

    return false;
  }
}

/* Called with *i just past a `$`.  Returns false when the compiler
 * would reject the substitution: bad `${...}` contents, an unmatched
 * `${`, or the bare qualified form `$a::b`. */
static bool buf_check_dollar(const char *s, size_t n, size_t *i) {
  size_t j;

  if (*i >= n) {
    return true;
  }

  if (s[*i] == '{') {
    size_t start = *i + 1;

    j = start;

    while (j < n && s[j] != '}') {
      j++;
    }

    if (j >= n || !ref_is_valid(s + start, j - start)) {
      return false;
    }

    *i = j + 1;
    return true;
  }

  if (is_name_start((unsigned char)s[*i])) {
    j = *i + 1;

    while (j < n && is_name_char((unsigned char)s[j])) {
      j++;
    }

    if (j + 2 < n && s[j] == ':' && s[j + 1] == ':' &&
        is_name_char((unsigned char)s[j + 2])) {
      return false;
    }

    *i = j;
  }

  return true;
}

/* ---- balance checks over the buffer (ports of lcl-scan.c) --------- */

static bool buf_skip_brace(const char *s, size_t n, size_t *i) {
  long depth = 1;

  while (*i < n) {
    char c = s[(*i)++];

    if (c == '\\') {
      if (*i < n) {
        (*i)++;
      }
    } else if (c == '{') {
      depth++;
    } else if (c == '}') {
      if (--depth == 0) {
        return true;
      }
    }
  }

  return false;
}

static bool buf_skip_balanced(const char *s, size_t n, size_t *i, char open,
                              char close, int rec);

/* A quoted run as the word scanner compiles it: `$` substitutions are
 * validated and `[` opens a subcommand that must close. */
static bool buf_skip_dquote(const char *s, size_t n, size_t *i, int rec) {
  while (*i < n) {
    char c = s[(*i)++];

    if (c == '"') {
      return true;
    }

    if (c == '\\' && *i < n) {
      (*i)++;
    } else if (c == '$' && !buf_check_dollar(s, n, i)) {
      return false;
    } else if (c == '[' && !buf_skip_balanced(s, n, i, '[', ']', rec + 1)) {
      return false;
    }
  }

  return false;
}

static bool buf_skip_balanced(const char *s, size_t n, size_t *i, char open,
                              char close, int rec) {
  long depth = 1;
  bool word_start = true;

  if (rec > MAX_NEST) {
    return false;
  }

  while (*i < n) {
    char c = s[(*i)++];
    bool was_start = word_start;

    word_start = is_word_delim((unsigned char)c);

    if (c == '\\') {
      if (*i < n) {
        (*i)++;
      }

      continue;
    }

    if (c == '$') {
      if (!buf_check_dollar(s, n, i)) {
        return false;
      }

      continue;
    }

    if (c == '@' && was_start &&
        (*i >= n || is_word_delim((unsigned char)s[*i]))) {
      return false; /* "expected a word after '@'" */
    }

    if (c == open) {
      depth++;
    } else if (c == close) {
      if (--depth == 0) {
        return true;
      }
    } else if (c == '{') {
      if (!buf_skip_brace(s, n, i)) {
        return false;
      }
    } else if (c == '(' && open != '(') {
      if (!buf_skip_balanced(s, n, i, '(', ')', rec + 1)) {
        return false;
      }
    } else if (c == '[' && open != '[') {
      if (!buf_skip_balanced(s, n, i, '[', ']', rec + 1)) {
        return false;
      }
    } else if (c == '"') {
      if (!buf_skip_dquote(s, n, i, rec)) {
        return false;
      }
    }
  }

  return false;
}

/* Would Lcl's compiler accept this brace content as statements?  Walk
 * it at statement level: comments hide the rest of their line, and
 * every `"`, `[`, `(` and `{` must close. */
static bool content_is_code(const char *s, size_t n) {
  size_t i = 0;
  bool word_start = true;

  while (i < n) {
    char c = s[i++];
    bool was_start = word_start;

    word_start = is_word_delim((unsigned char)c);

    if (c == '\\') {
      if (i < n) {
        i++;
      }
    } else if (c == '$') {
      if (!buf_check_dollar(s, n, &i)) {
        return false;
      }
    } else if (c == '@' && was_start &&
               (i >= n || is_word_delim((unsigned char)s[i]))) {
      return false;
    } else if (c == ';' && i < n && s[i] == ';') {
      while (i < n && s[i] != '\n') {
        i++;
      }
    } else if (c == '"') {
      if (!buf_skip_dquote(s, n, &i, 0)) {
        return false;
      }
    } else if (c == '[') {
      if (!buf_skip_balanced(s, n, &i, '[', ']', 0)) {
        return false;
      }
    } else if (c == '(') {
      if (!buf_skip_balanced(s, n, &i, '(', ')', 0)) {
        return false;
      }
    } else if (c == '{') {
      if (!buf_skip_brace(s, n, &i)) {
        return false;
      }
    } else if (c == ']' || c == ')') {
      return false;
    }
  }

  return true;
}

/* ---- numeric literal grammar (port of lcl_num_literal_classify) --- */

static bool is_numeric_literal(const char *s, size_t n) {
  size_t i = 0;
  bool has_frac = false;
  bool has_exp = false;

  if (n == 0) {
    return false;
  }

  if (s[i] == '-') {
    i++;
  }

  if (i >= n || s[i] < '0' || s[i] > '9') {
    return false;
  }

  if (s[i] == '0') {
    i++;

    if (i < n && s[i] >= '0' && s[i] <= '9') {
      return false;
    }
  } else {
    while (i < n && s[i] >= '0' && s[i] <= '9') {
      i++;
    }
  }

  if (i == n) {
    return !(n == 2 && s[0] == '-' && s[1] == '0');
  }

  if (s[i] == '.') {
    i++;

    if (i >= n || s[i] < '0' || s[i] > '9') {
      return false;
    }

    while (i < n && s[i] >= '0' && s[i] <= '9') {
      i++;
    }

    has_frac = true;
  }

  if (i < n && (s[i] == 'e' || s[i] == 'E')) {
    i++;

    if (i < n && (s[i] == '+' || s[i] == '-')) {
      i++;
    }

    if (i >= n || s[i] < '0' || s[i] > '9') {
      return false;
    }

    while (i < n && s[i] >= '0' && s[i] <= '9') {
      i++;
    }

    has_exp = true;
  }

  return i == n && (has_frac || has_exp);
}

/* ---- token scanners ------------------------------------------------ */

#define NUM_BUF 64

static bool scan_string_content(TSLexer *lexer) {
  size_t len = 0;

  for (;;) {
    int32_t c = lexer->lookahead;

    if (lexer->eof(lexer) || c == '"' || c == '\\' || c == '[') {
      break;
    }

    if (c == '$') {
      lexer->mark_end(lexer);
      advance(lexer);

      if (starts_substitution(lexer->lookahead)) {
        break;
      }

      len++;
      lexer->mark_end(lexer);
      continue;
    }

    advance(lexer);
    len++;
    lexer->mark_end(lexer);
  }

  if (len == 0) {
    return false;
  }

  lexer->result_symbol = STRING_CONTENT;
  return true;
}

/* `;;` (already consumed) to end of line, or to the delimiter closing
 * the enclosing word.
 * Delimiters of the enclosing kind inside the comment nest, and an
 * unclosed opener carries over to later comments in the same word via
 * the level's `extra` counter (Lcl counts them all when finding the
 * word's extent). */
static bool scan_comment(Scanner *s, TSLexer *lexer) {
  uint8_t ctx = top_ctx(s);
  uint8_t *extra = top_extra(s);
  int32_t open = 0;
  int32_t close = 0;

  switch (ctx) {
  case CTX_BRACE:
  case CTX_DICT:
    open = '{';
    close = '}';
    break;
  case CTX_BRACKET:
    open = '[';
    close = ']';
    break;
  case CTX_PAREN:
    open = '(';
    close = ')';
    break;
  default:
    break;
  }

  /* the caller has consumed ";;" */
  lexer->mark_end(lexer);

  while (!lexer->eof(lexer)) {
    int32_t c = lexer->lookahead;

    if (c == '\n') {
      break;
    }

    if (c == '\\' && close != 0) {
      advance(lexer);

      if (lexer->eof(lexer) || lexer->lookahead == '\n') {
        lexer->mark_end(lexer);
        break;
      }

      advance(lexer);
      lexer->mark_end(lexer);
      continue;
    }

    if (c == open && extra) {
      if (*extra < 255) {
        (*extra)++;
      }
    } else if (c == close) {
      if (extra && *extra > 0) {
        (*extra)--;
      } else {
        break; /* this delimiter closes the enclosing word */
      }
    }

    advance(lexer);
    lexer->mark_end(lexer);
  }

  lexer->result_symbol = COMMENT;
  return true;
}

/* Scan a bare word (or number) starting at the lexer position.  `pre`
 * is a character the caller already consumed as the word's first
 * character (0 if none).  Returns false if no word starts here. */
static bool scan_bare_word(Scanner *s, TSLexer *lexer, const bool *valid,
                           int32_t pre) {
  char text[NUM_BUF];
  size_t len = 0; /* characters accepted */
  bool ascii = true;
  bool first = true;

  if (pre) {
    text[0] = pre < 128 ? (char)pre : 'x';
    ascii = pre < 128;
    len = 1;
    first = false;
    lexer->mark_end(lexer);
  }

  for (;;) {
    int32_t c = lexer->lookahead;

    if (lexer->eof(lexer) || is_word_delim(c) || c == ']' || c == '[' ||
        c == '"' || c == '{' || c == '}' || c == '(' || c == ')') {
      break;
    }

    if (first && c == '@') {
      return false;
    }

    if (first && c == ',') {
      /* `,word` is an unquote marker (parser tokens); a run of commas
       * followed by a delimiter is literal text, e.g. `{,}`. */
      while (lexer->lookahead == ',') {
        advance(lexer);
        len++;
      }

      c = lexer->lookahead;

      if (!(lexer->eof(lexer) || is_word_delim(c) || c == ']' || c == ')' ||
            c == '}')) {
        return false;
      }

      ascii = false;
      first = false;
      lexer->mark_end(lexer);
      continue;
    }

    if (c == '$') {
      lexer->mark_end(lexer);
      advance(lexer);

      if (starts_substitution(lexer->lookahead)) {
        break;
      }

      if (len < NUM_BUF) {
        text[len] = '$';
      }

      len++;
      first = false;
      lexer->mark_end(lexer);
      continue;
    }

    if (c == '#' && first) {
      lexer->mark_end(lexer);
      advance(lexer);

      if (lexer->lookahead == '{') {
        advance(lexer);
        lexer->mark_end(lexer);
        push_ctx(s, CTX_DICT);
        lexer->result_symbol = HASH_LBRACE;
        return true;
      }

      if (len < NUM_BUF) {
        text[len] = '#';
      }

      len++;
      first = false;
      lexer->mark_end(lexer);
      continue;
    }

    if (c == '\\') {
      lexer->mark_end(lexer);
      advance(lexer);

      if (lexer->lookahead == '\n' || lexer->eof(lexer)) {
        /* line continuation (or trailing backslash): not part of a word */
        if (first) {
          return false;
        }

        break;
      }

      advance(lexer);
      ascii = false; /* escapes never form a numeric literal */
      len += 2;
      first = false;
      lexer->mark_end(lexer);
      continue;
    }

    if (c >= 128) {
      ascii = false;
    } else if (len < NUM_BUF) {
      text[len] = (char)c;
    }

    advance(lexer);
    len++;
    first = false;
    lexer->mark_end(lexer);
  }

  if (len == 0) {
    return false;
  }

  if (valid[NUMBER] && ascii && len <= NUM_BUF &&
      is_numeric_literal(text, len)) {
    lexer->result_symbol = NUMBER;
  } else {
    lexer->result_symbol = BARE_WORD;
  }

  return true;
}

/* At a `{`: read the literal's extent and decide whether it is code.
 * Emits braced_literal for non-code contents, otherwise the `{` token
 * (entering a brace context). */
static bool scan_brace(Scanner *s, TSLexer *lexer, const bool *valid) {
  advance(lexer); /* '{' */
  lexer->mark_end(lexer);

  if (valid[BRACED_LITERAL] && read_brace_literal(s, lexer) &&
      !content_is_code(s->buf, s->len)) {
    lexer->mark_end(lexer);
    lexer->result_symbol = BRACED_LITERAL;
    return true;
  }

  push_ctx(s, CTX_BRACE);
  lexer->result_symbol = LBRACE;
  return true;
}

/* ---- entry points -------------------------------------------------- */

void *tree_sitter_lcl_external_scanner_create(void) {
  return calloc(1, sizeof(Scanner));
}

void tree_sitter_lcl_external_scanner_destroy(void *payload) {
  Scanner *s = (Scanner *)payload;

  if (s) {
    free(s->buf);
    free(s);
  }
}

unsigned tree_sitter_lcl_external_scanner_serialize(void *payload,
                                                    char *buffer) {
  Scanner *s = (Scanner *)payload;
  unsigned n = 0;
  uint16_t i;

  buffer[n++] = (char)(s->depth & 0xff);
  buffer[n++] = (char)(s->depth >> 8);
  buffer[n++] = (char)(s->overflow & 0xff);
  buffer[n++] = (char)(s->overflow >> 8);

  for (i = 0; i < s->depth; i++) {
    buffer[n++] = (char)s->ctx[i];
    buffer[n++] = (char)s->extra[i];
  }

  return n;
}

void tree_sitter_lcl_external_scanner_deserialize(void *payload,
                                                  const char *buffer,
                                                  unsigned length) {
  Scanner *s = (Scanner *)payload;
  unsigned n = 0;
  uint16_t i;

  s->depth = 0;
  s->overflow = 0;

  if (length < 4) {
    return;
  }

  s->depth = (uint16_t)((unsigned char)buffer[0] |
                        ((unsigned char)buffer[1] << 8));
  s->overflow = (uint16_t)((unsigned char)buffer[2] |
                           ((unsigned char)buffer[3] << 8));
  n = 4;

  if (s->depth > MAX_DEPTH || length < 4 + 2u * s->depth) {
    s->depth = 0;
    s->overflow = 0;
    return;
  }

  for (i = 0; i < s->depth; i++) {
    s->ctx[i] = (uint8_t)buffer[n++];
    s->extra[i] = (uint8_t)buffer[n++];
  }
}

bool tree_sitter_lcl_external_scanner_scan(void *payload, TSLexer *lexer,
                                           const bool *valid_symbols) {
  Scanner *s = (Scanner *)payload;
  int32_t c;

  if (top_ctx(s) == CTX_STRING) {
    c = lexer->lookahead;

    if (lexer->eof(lexer)) {
      return false;
    }

    if (c == '"') {
      advance(lexer);
      pop_ctx(s);
      lexer->result_symbol = DQUOTE;
      return true;
    }

    if (c == '[') {
      advance(lexer);
      push_ctx(s, CTX_BRACKET);
      lexer->result_symbol = LBRACKET;
      return true;
    }

    /* `\` escapes and `$name` / `${...}` are parser tokens */
    return scan_string_content(lexer);
  }

  while (is_hws(lexer->lookahead)) {
    skip(lexer);
  }

  if (lexer->eof(lexer)) {
    return false;
  }

  c = lexer->lookahead;

  switch (c) {
  case '\n':
    return false;

  case ';':
    advance(lexer);

    if (lexer->lookahead != ';') {
      return false; /* command terminator: parser token */
    }

    advance(lexer);
    return scan_comment(s, lexer);

  case '{':
    return scan_brace(s, lexer, valid_symbols);

  case '}': {
    uint8_t ctx = top_ctx(s);
    uint8_t *extra = top_extra(s);

    if (ctx == CTX_BRACE && extra && *extra > 0) {
      /* closes a `{` that an earlier comment opened: literal text */
      (*extra)--;
      advance(lexer);
      return scan_bare_word(s, lexer, valid_symbols, '}');
    }

    advance(lexer);

    if (ctx == CTX_BRACE || ctx == CTX_DICT) {
      pop_ctx(s);
    }

    lexer->result_symbol = RBRACE;
    return true;
  }

  case '[':
    advance(lexer);
    push_ctx(s, CTX_BRACKET);
    lexer->result_symbol = LBRACKET;
    return true;

  case ']':
    advance(lexer);

    if (top_ctx(s) == CTX_BRACKET) {
      pop_ctx(s);
    }

    lexer->result_symbol = RBRACKET;
    return true;

  case '(':
    advance(lexer);
    push_ctx(s, CTX_PAREN);
    lexer->result_symbol = LPAREN;
    return true;

  case ')':
    advance(lexer);

    if (top_ctx(s) == CTX_PAREN) {
      pop_ctx(s);
    }

    lexer->result_symbol = RPAREN;
    return true;

  case '"':
    advance(lexer);
    push_ctx(s, CTX_STRING);
    lexer->result_symbol = DQUOTE;
    return true;

  default:
    return scan_bare_word(s, lexer, valid_symbols, 0);
  }
}
