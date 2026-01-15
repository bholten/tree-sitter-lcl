/**
 * External scanner for Lcl grammar
 * Handles balanced braces which can't be expressed in pure tree-sitter grammar
 */

#include "tree_sitter/parser.h"
#include <stdbool.h>
#include <stdint.h>

// Token types - must match order in grammar.js externals array
enum TokenType {
  BRACED_CONTENT,
};

// Scanner state (none needed for braces - just need to track depth during scan)
void *tree_sitter_lcl_external_scanner_create(void) {
  return NULL;
}

void tree_sitter_lcl_external_scanner_destroy(void *payload) {
  // Nothing to free
}

unsigned tree_sitter_lcl_external_scanner_serialize(void *payload, char *buffer) {
  return 0;  // No state to serialize
}

void tree_sitter_lcl_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
  // No state to deserialize
}

static void advance(TSLexer *lexer) {
  lexer->advance(lexer, false);
}

static void skip(TSLexer *lexer) {
  lexer->advance(lexer, true);
}

/**
 * Scan for balanced braced content: everything between { and } including nested braces.
 * The opening { has already been consumed by the grammar; we scan until the matching }.
 */
static bool scan_braced_content(TSLexer *lexer) {
  int depth = 1;  // We're already inside one {

  while (depth > 0 && !lexer->eof(lexer)) {
    switch (lexer->lookahead) {
      case '{':
        depth++;
        advance(lexer);
        break;
      case '}':
        depth--;
        if (depth > 0) {
          advance(lexer);
        }
        // When depth == 0, don't consume the final } - grammar handles it
        break;
      case '\\':
        // Consume backslash and the next character (escape sequence)
        advance(lexer);
        if (!lexer->eof(lexer)) {
          advance(lexer);
        }
        break;
      default:
        advance(lexer);
        break;
    }
  }

  return depth == 0;
}

bool tree_sitter_lcl_external_scanner_scan(
  void *payload,
  TSLexer *lexer,
  const bool *valid_symbols
) {
  if (valid_symbols[BRACED_CONTENT]) {
    lexer->result_symbol = BRACED_CONTENT;
    return scan_braced_content(lexer);
  }

  return false;
}
