#include "tree_sitter/parser.h"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif

#define LANGUAGE_VERSION 14
#define STATE_COUNT 52
#define LARGE_STATE_COUNT 24
#define SYMBOL_COUNT 29
#define ALIAS_COUNT 0
#define TOKEN_COUNT 17
#define EXTERNAL_TOKEN_COUNT 0
#define FIELD_COUNT 2
#define MAX_ALIAS_SEQUENCE_LENGTH 4
#define PRODUCTION_ID_COUNT 5

enum ts_symbol_identifiers {
  aux_sym__terminator_token1 = 1,
  anon_sym_SEMI = 2,
  sym_comment = 3,
  sym_line_continuation = 4,
  sym_variable = 5,
  sym_expansion = 6,
  sym_bare_word = 7,
  anon_sym_LBRACE = 8,
  anon_sym_RBRACE = 9,
  sym_quoted_string = 10,
  anon_sym_LPAREN = 11,
  aux_sym_list_literal_token1 = 12,
  anon_sym_RPAREN = 13,
  anon_sym_POUND_LBRACE = 14,
  anon_sym_LBRACK = 15,
  anon_sym_RBRACK = 16,
  sym_source_file = 17,
  sym__statement = 18,
  sym_command = 19,
  sym__terminator = 20,
  sym__word = 21,
  sym_braced_block = 22,
  sym_list_literal = 23,
  sym_dict_literal = 24,
  sym_subcommand = 25,
  aux_sym_source_file_repeat1 = 26,
  aux_sym_command_repeat1 = 27,
  aux_sym_list_literal_repeat1 = 28,
};

static const char * const ts_symbol_names[] = {
  [ts_builtin_sym_end] = "end",
  [aux_sym__terminator_token1] = "_terminator_token1",
  [anon_sym_SEMI] = ";",
  [sym_comment] = "comment",
  [sym_line_continuation] = "line_continuation",
  [sym_variable] = "variable",
  [sym_expansion] = "expansion",
  [sym_bare_word] = "bare_word",
  [anon_sym_LBRACE] = "{",
  [anon_sym_RBRACE] = "}",
  [sym_quoted_string] = "quoted_string",
  [anon_sym_LPAREN] = "(",
  [aux_sym_list_literal_token1] = "list_literal_token1",
  [anon_sym_RPAREN] = ")",
  [anon_sym_POUND_LBRACE] = "#{",
  [anon_sym_LBRACK] = "[",
  [anon_sym_RBRACK] = "]",
  [sym_source_file] = "source_file",
  [sym__statement] = "_statement",
  [sym_command] = "command",
  [sym__terminator] = "_terminator",
  [sym__word] = "_word",
  [sym_braced_block] = "braced_block",
  [sym_list_literal] = "list_literal",
  [sym_dict_literal] = "dict_literal",
  [sym_subcommand] = "subcommand",
  [aux_sym_source_file_repeat1] = "source_file_repeat1",
  [aux_sym_command_repeat1] = "command_repeat1",
  [aux_sym_list_literal_repeat1] = "list_literal_repeat1",
};

static const TSSymbol ts_symbol_map[] = {
  [ts_builtin_sym_end] = ts_builtin_sym_end,
  [aux_sym__terminator_token1] = aux_sym__terminator_token1,
  [anon_sym_SEMI] = anon_sym_SEMI,
  [sym_comment] = sym_comment,
  [sym_line_continuation] = sym_line_continuation,
  [sym_variable] = sym_variable,
  [sym_expansion] = sym_expansion,
  [sym_bare_word] = sym_bare_word,
  [anon_sym_LBRACE] = anon_sym_LBRACE,
  [anon_sym_RBRACE] = anon_sym_RBRACE,
  [sym_quoted_string] = sym_quoted_string,
  [anon_sym_LPAREN] = anon_sym_LPAREN,
  [aux_sym_list_literal_token1] = aux_sym_list_literal_token1,
  [anon_sym_RPAREN] = anon_sym_RPAREN,
  [anon_sym_POUND_LBRACE] = anon_sym_POUND_LBRACE,
  [anon_sym_LBRACK] = anon_sym_LBRACK,
  [anon_sym_RBRACK] = anon_sym_RBRACK,
  [sym_source_file] = sym_source_file,
  [sym__statement] = sym__statement,
  [sym_command] = sym_command,
  [sym__terminator] = sym__terminator,
  [sym__word] = sym__word,
  [sym_braced_block] = sym_braced_block,
  [sym_list_literal] = sym_list_literal,
  [sym_dict_literal] = sym_dict_literal,
  [sym_subcommand] = sym_subcommand,
  [aux_sym_source_file_repeat1] = aux_sym_source_file_repeat1,
  [aux_sym_command_repeat1] = aux_sym_command_repeat1,
  [aux_sym_list_literal_repeat1] = aux_sym_list_literal_repeat1,
};

static const TSSymbolMetadata ts_symbol_metadata[] = {
  [ts_builtin_sym_end] = {
    .visible = false,
    .named = true,
  },
  [aux_sym__terminator_token1] = {
    .visible = false,
    .named = false,
  },
  [anon_sym_SEMI] = {
    .visible = true,
    .named = false,
  },
  [sym_comment] = {
    .visible = true,
    .named = true,
  },
  [sym_line_continuation] = {
    .visible = true,
    .named = true,
  },
  [sym_variable] = {
    .visible = true,
    .named = true,
  },
  [sym_expansion] = {
    .visible = true,
    .named = true,
  },
  [sym_bare_word] = {
    .visible = true,
    .named = true,
  },
  [anon_sym_LBRACE] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_RBRACE] = {
    .visible = true,
    .named = false,
  },
  [sym_quoted_string] = {
    .visible = true,
    .named = true,
  },
  [anon_sym_LPAREN] = {
    .visible = true,
    .named = false,
  },
  [aux_sym_list_literal_token1] = {
    .visible = false,
    .named = false,
  },
  [anon_sym_RPAREN] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_POUND_LBRACE] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LBRACK] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_RBRACK] = {
    .visible = true,
    .named = false,
  },
  [sym_source_file] = {
    .visible = true,
    .named = true,
  },
  [sym__statement] = {
    .visible = false,
    .named = true,
  },
  [sym_command] = {
    .visible = true,
    .named = true,
  },
  [sym__terminator] = {
    .visible = false,
    .named = true,
  },
  [sym__word] = {
    .visible = false,
    .named = true,
  },
  [sym_braced_block] = {
    .visible = true,
    .named = true,
  },
  [sym_list_literal] = {
    .visible = true,
    .named = true,
  },
  [sym_dict_literal] = {
    .visible = true,
    .named = true,
  },
  [sym_subcommand] = {
    .visible = true,
    .named = true,
  },
  [aux_sym_source_file_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_command_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_list_literal_repeat1] = {
    .visible = false,
    .named = false,
  },
};

enum ts_field_identifiers {
  field_arg = 1,
  field_name = 2,
};

static const char * const ts_field_names[] = {
  [0] = NULL,
  [field_arg] = "arg",
  [field_name] = "name",
};

static const TSFieldMapSlice ts_field_map_slices[PRODUCTION_ID_COUNT] = {
  [1] = {.index = 0, .length = 1},
  [2] = {.index = 1, .length = 1},
  [3] = {.index = 2, .length = 2},
  [4] = {.index = 4, .length = 2},
};

static const TSFieldMapEntry ts_field_map_entries[] = {
  [0] =
    {field_name, 0},
  [1] =
    {field_arg, 0},
  [2] =
    {field_arg, 1, .inherited = true},
    {field_name, 0},
  [4] =
    {field_arg, 0, .inherited = true},
    {field_arg, 1, .inherited = true},
};

static const TSSymbol ts_alias_sequences[PRODUCTION_ID_COUNT][MAX_ALIAS_SEQUENCE_LENGTH] = {
  [0] = {0},
};

static const uint16_t ts_non_terminal_alias_map[] = {
  0,
};

static const TSStateId ts_primary_state_ids[STATE_COUNT] = {
  [0] = 0,
  [1] = 1,
  [2] = 2,
  [3] = 3,
  [4] = 4,
  [5] = 3,
  [6] = 6,
  [7] = 4,
  [8] = 8,
  [9] = 9,
  [10] = 10,
  [11] = 11,
  [12] = 12,
  [13] = 13,
  [14] = 14,
  [15] = 15,
  [16] = 16,
  [17] = 17,
  [18] = 17,
  [19] = 16,
  [20] = 12,
  [21] = 15,
  [22] = 14,
  [23] = 13,
  [24] = 24,
  [25] = 25,
  [26] = 26,
  [27] = 27,
  [28] = 28,
  [29] = 29,
  [30] = 30,
  [31] = 30,
  [32] = 32,
  [33] = 28,
  [34] = 34,
  [35] = 26,
  [36] = 24,
  [37] = 29,
  [38] = 32,
  [39] = 34,
  [40] = 27,
  [41] = 41,
  [42] = 42,
  [43] = 25,
  [44] = 44,
  [45] = 45,
  [46] = 46,
  [47] = 47,
  [48] = 47,
  [49] = 45,
  [50] = 50,
  [51] = 51,
};

static TSCharacterRange sym_bare_word_character_set_1[] = {
  {0, 0x08}, {0x0e, 0x1f}, {'!', '!'}, {'#', '#'}, {'%', '\''}, {'*', ':'}, {'<', '?'}, {'A', 'Z'},
  {'\\', '\\'}, {'^', 'z'}, {'|', '|'}, {'~', 0x10ffff},
};

static bool ts_lex(TSLexer *lexer, TSStateId state) {
  START_LEXER();
  eof = lexer->eof(lexer);
  switch (state) {
    case 0:
      if (eof) ADVANCE(14);
      ADVANCE_MAP(
        '\n', 15,
        '"', 3,
        '#', 27,
        '$', 7,
        '(', 37,
        ')', 39,
        '-', 28,
        ';', 16,
        '@', 4,
        '[', 41,
        '\\', 22,
        ']', 42,
        '{', 34,
        '}', 35,
      );
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(0);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(23);
      if (('!' <= lookahead && lookahead <= '&') ||
          lookahead == '*' ||
          lookahead == '+' ||
          lookahead == '/' ||
          ('<' <= lookahead && lookahead <= '>') ||
          lookahead == '^' ||
          ('|' <= lookahead && lookahead <= '~')) ADVANCE(30);
      if (('A' <= lookahead && lookahead <= '_') ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(24);
      if (lookahead != 0 &&
          (lookahead < '\t' || '\r' < lookahead)) ADVANCE(33);
      END_STATE();
    case 1:
      if (lookahead == '\n') ADVANCE(18);
      END_STATE();
    case 2:
      ADVANCE_MAP(
        '\n', 38,
        '"', 3,
        '#', 27,
        '$', 7,
        '(', 37,
        ')', 39,
        '-', 28,
        ';', 6,
        '@', 4,
        '[', 41,
        '\\', 22,
        ']', 42,
        '{', 34,
        '}', 35,
      );
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(2);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(23);
      if (('!' <= lookahead && lookahead <= '&') ||
          lookahead == '*' ||
          lookahead == '+' ||
          lookahead == '/' ||
          ('<' <= lookahead && lookahead <= '>') ||
          lookahead == '^' ||
          ('|' <= lookahead && lookahead <= '~')) ADVANCE(30);
      if (('A' <= lookahead && lookahead <= '_') ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(24);
      if (lookahead != 0 &&
          (lookahead < '\t' || '\r' < lookahead)) ADVANCE(33);
      END_STATE();
    case 3:
      if (lookahead == '"') ADVANCE(36);
      if (lookahead == '\\') ADVANCE(11);
      if (lookahead != 0) ADVANCE(3);
      END_STATE();
    case 4:
      if (lookahead == '$') ADVANCE(10);
      END_STATE();
    case 5:
      if (lookahead == ':') ADVANCE(9);
      END_STATE();
    case 6:
      if (lookahead == ';') ADVANCE(17);
      END_STATE();
    case 7:
      if (lookahead == '{') ADVANCE(12);
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(20);
      END_STATE();
    case 8:
      if (lookahead == '}') ADVANCE(19);
      if (lookahead != 0) ADVANCE(8);
      END_STATE();
    case 9:
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(20);
      END_STATE();
    case 10:
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(21);
      END_STATE();
    case 11:
      if (lookahead != 0 &&
          lookahead != '\n') ADVANCE(3);
      END_STATE();
    case 12:
      if (lookahead != 0 &&
          lookahead != '}') ADVANCE(8);
      END_STATE();
    case 13:
      if (eof) ADVANCE(14);
      ADVANCE_MAP(
        '\n', 15,
        '"', 3,
        '#', 27,
        '$', 7,
        '(', 37,
        '-', 28,
        ';', 16,
        '@', 4,
        '[', 41,
        '\\', 22,
        '{', 34,
        '}', 35,
      );
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(13);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(23);
      if (('!' <= lookahead && lookahead <= '&') ||
          lookahead == '*' ||
          lookahead == '+' ||
          lookahead == '/' ||
          ('<' <= lookahead && lookahead <= '>') ||
          lookahead == '^' ||
          ('|' <= lookahead && lookahead <= '~')) ADVANCE(30);
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(24);
      if (lookahead != 0 &&
          (lookahead < '\t' || '\r' < lookahead) &&
          (lookahead < '(' || '+' < lookahead) &&
          (lookahead < '@' || '_' < lookahead)) ADVANCE(33);
      END_STATE();
    case 14:
      ACCEPT_TOKEN(ts_builtin_sym_end);
      END_STATE();
    case 15:
      ACCEPT_TOKEN(aux_sym__terminator_token1);
      if (lookahead == '\n') ADVANCE(15);
      END_STATE();
    case 16:
      ACCEPT_TOKEN(anon_sym_SEMI);
      if (lookahead == ';') ADVANCE(17);
      END_STATE();
    case 17:
      ACCEPT_TOKEN(sym_comment);
      if (lookahead != 0 &&
          lookahead != '\n') ADVANCE(17);
      END_STATE();
    case 18:
      ACCEPT_TOKEN(sym_line_continuation);
      END_STATE();
    case 19:
      ACCEPT_TOKEN(sym_variable);
      END_STATE();
    case 20:
      ACCEPT_TOKEN(sym_variable);
      if (lookahead == ':') ADVANCE(5);
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(20);
      END_STATE();
    case 21:
      ACCEPT_TOKEN(sym_expansion);
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(21);
      END_STATE();
    case 22:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == '\n') ADVANCE(18);
      if (lookahead == '\r') ADVANCE(1);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 23:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == '.') ADVANCE(29);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(23);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 24:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == ':') ADVANCE(26);
      if (lookahead == '!' ||
          lookahead == '-' ||
          lookahead == '?') ADVANCE(32);
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(24);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 25:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == ':') ADVANCE(26);
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(25);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 26:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == ':') ADVANCE(31);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 27:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == '{') ADVANCE(40);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 28:
      ACCEPT_TOKEN(sym_bare_word);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(23);
      if (lookahead == '!' ||
          lookahead == '%' ||
          lookahead == '&' ||
          lookahead == '*' ||
          lookahead == '+' ||
          lookahead == '-' ||
          lookahead == '/' ||
          ('<' <= lookahead && lookahead <= '>') ||
          lookahead == '^' ||
          lookahead == '|' ||
          lookahead == '~') ADVANCE(30);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 29:
      ACCEPT_TOKEN(sym_bare_word);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(29);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 30:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == '!' ||
          lookahead == '%' ||
          lookahead == '&' ||
          lookahead == '*' ||
          lookahead == '+' ||
          lookahead == '-' ||
          lookahead == '/' ||
          ('<' <= lookahead && lookahead <= '>') ||
          lookahead == '^' ||
          lookahead == '|' ||
          lookahead == '~') ADVANCE(30);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 31:
      ACCEPT_TOKEN(sym_bare_word);
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(25);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 32:
      ACCEPT_TOKEN(sym_bare_word);
      if (lookahead == '!' ||
          lookahead == '-' ||
          ('0' <= lookahead && lookahead <= '9') ||
          lookahead == '?' ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(32);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 33:
      ACCEPT_TOKEN(sym_bare_word);
      if ((!eof && set_contains(sym_bare_word_character_set_1, 12, lookahead))) ADVANCE(33);
      END_STATE();
    case 34:
      ACCEPT_TOKEN(anon_sym_LBRACE);
      END_STATE();
    case 35:
      ACCEPT_TOKEN(anon_sym_RBRACE);
      END_STATE();
    case 36:
      ACCEPT_TOKEN(sym_quoted_string);
      END_STATE();
    case 37:
      ACCEPT_TOKEN(anon_sym_LPAREN);
      END_STATE();
    case 38:
      ACCEPT_TOKEN(aux_sym_list_literal_token1);
      END_STATE();
    case 39:
      ACCEPT_TOKEN(anon_sym_RPAREN);
      END_STATE();
    case 40:
      ACCEPT_TOKEN(anon_sym_POUND_LBRACE);
      END_STATE();
    case 41:
      ACCEPT_TOKEN(anon_sym_LBRACK);
      END_STATE();
    case 42:
      ACCEPT_TOKEN(anon_sym_RBRACK);
      END_STATE();
    default:
      return false;
  }
}

static const TSLexMode ts_lex_modes[STATE_COUNT] = {
  [0] = {.lex_state = 0},
  [1] = {.lex_state = 13},
  [2] = {.lex_state = 13},
  [3] = {.lex_state = 13},
  [4] = {.lex_state = 13},
  [5] = {.lex_state = 13},
  [6] = {.lex_state = 13},
  [7] = {.lex_state = 13},
  [8] = {.lex_state = 13},
  [9] = {.lex_state = 13},
  [10] = {.lex_state = 2},
  [11] = {.lex_state = 13},
  [12] = {.lex_state = 2},
  [13] = {.lex_state = 2},
  [14] = {.lex_state = 2},
  [15] = {.lex_state = 2},
  [16] = {.lex_state = 2},
  [17] = {.lex_state = 2},
  [18] = {.lex_state = 2},
  [19] = {.lex_state = 2},
  [20] = {.lex_state = 2},
  [21] = {.lex_state = 2},
  [22] = {.lex_state = 2},
  [23] = {.lex_state = 2},
  [24] = {.lex_state = 13},
  [25] = {.lex_state = 2},
  [26] = {.lex_state = 13},
  [27] = {.lex_state = 2},
  [28] = {.lex_state = 13},
  [29] = {.lex_state = 13},
  [30] = {.lex_state = 13},
  [31] = {.lex_state = 2},
  [32] = {.lex_state = 13},
  [33] = {.lex_state = 2},
  [34] = {.lex_state = 2},
  [35] = {.lex_state = 2},
  [36] = {.lex_state = 2},
  [37] = {.lex_state = 2},
  [38] = {.lex_state = 2},
  [39] = {.lex_state = 13},
  [40] = {.lex_state = 13},
  [41] = {.lex_state = 13},
  [42] = {.lex_state = 13},
  [43] = {.lex_state = 13},
  [44] = {.lex_state = 13},
  [45] = {.lex_state = 13},
  [46] = {.lex_state = 13},
  [47] = {.lex_state = 13},
  [48] = {.lex_state = 13},
  [49] = {.lex_state = 13},
  [50] = {.lex_state = 13},
  [51] = {.lex_state = 0},
};

static const uint16_t ts_parse_table[LARGE_STATE_COUNT][SYMBOL_COUNT] = {
  [0] = {
    [ts_builtin_sym_end] = ACTIONS(1),
    [aux_sym__terminator_token1] = ACTIONS(1),
    [anon_sym_SEMI] = ACTIONS(1),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(1),
    [sym_expansion] = ACTIONS(1),
    [sym_bare_word] = ACTIONS(1),
    [anon_sym_LBRACE] = ACTIONS(1),
    [anon_sym_RBRACE] = ACTIONS(1),
    [sym_quoted_string] = ACTIONS(1),
    [anon_sym_LPAREN] = ACTIONS(1),
    [aux_sym_list_literal_token1] = ACTIONS(1),
    [anon_sym_RPAREN] = ACTIONS(1),
    [anon_sym_POUND_LBRACE] = ACTIONS(1),
    [anon_sym_LBRACK] = ACTIONS(1),
    [anon_sym_RBRACK] = ACTIONS(1),
  },
  [1] = {
    [sym_source_file] = STATE(51),
    [sym__statement] = STATE(6),
    [sym_command] = STATE(44),
    [sym__terminator] = STATE(6),
    [sym__word] = STATE(9),
    [sym_braced_block] = STATE(9),
    [sym_list_literal] = STATE(9),
    [sym_dict_literal] = STATE(9),
    [sym_subcommand] = STATE(9),
    [aux_sym_source_file_repeat1] = STATE(6),
    [ts_builtin_sym_end] = ACTIONS(5),
    [aux_sym__terminator_token1] = ACTIONS(7),
    [anon_sym_SEMI] = ACTIONS(9),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(11),
    [sym_expansion] = ACTIONS(11),
    [sym_bare_word] = ACTIONS(13),
    [anon_sym_LBRACE] = ACTIONS(15),
    [sym_quoted_string] = ACTIONS(11),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [2] = {
    [sym__statement] = STATE(2),
    [sym_command] = STATE(50),
    [sym__terminator] = STATE(2),
    [sym__word] = STATE(9),
    [sym_braced_block] = STATE(9),
    [sym_list_literal] = STATE(9),
    [sym_dict_literal] = STATE(9),
    [sym_subcommand] = STATE(9),
    [aux_sym_source_file_repeat1] = STATE(2),
    [ts_builtin_sym_end] = ACTIONS(23),
    [aux_sym__terminator_token1] = ACTIONS(25),
    [anon_sym_SEMI] = ACTIONS(28),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(31),
    [sym_expansion] = ACTIONS(31),
    [sym_bare_word] = ACTIONS(34),
    [anon_sym_LBRACE] = ACTIONS(37),
    [anon_sym_RBRACE] = ACTIONS(23),
    [sym_quoted_string] = ACTIONS(31),
    [anon_sym_LPAREN] = ACTIONS(40),
    [anon_sym_POUND_LBRACE] = ACTIONS(43),
    [anon_sym_LBRACK] = ACTIONS(46),
  },
  [3] = {
    [sym__statement] = STATE(7),
    [sym_command] = STATE(48),
    [sym__terminator] = STATE(7),
    [sym__word] = STATE(9),
    [sym_braced_block] = STATE(9),
    [sym_list_literal] = STATE(9),
    [sym_dict_literal] = STATE(9),
    [sym_subcommand] = STATE(9),
    [aux_sym_source_file_repeat1] = STATE(7),
    [aux_sym__terminator_token1] = ACTIONS(49),
    [anon_sym_SEMI] = ACTIONS(51),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(11),
    [sym_expansion] = ACTIONS(11),
    [sym_bare_word] = ACTIONS(13),
    [anon_sym_LBRACE] = ACTIONS(15),
    [anon_sym_RBRACE] = ACTIONS(53),
    [sym_quoted_string] = ACTIONS(11),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [4] = {
    [sym__statement] = STATE(2),
    [sym_command] = STATE(45),
    [sym__terminator] = STATE(2),
    [sym__word] = STATE(9),
    [sym_braced_block] = STATE(9),
    [sym_list_literal] = STATE(9),
    [sym_dict_literal] = STATE(9),
    [sym_subcommand] = STATE(9),
    [aux_sym_source_file_repeat1] = STATE(2),
    [aux_sym__terminator_token1] = ACTIONS(55),
    [anon_sym_SEMI] = ACTIONS(57),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(11),
    [sym_expansion] = ACTIONS(11),
    [sym_bare_word] = ACTIONS(13),
    [anon_sym_LBRACE] = ACTIONS(15),
    [anon_sym_RBRACE] = ACTIONS(59),
    [sym_quoted_string] = ACTIONS(11),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [5] = {
    [sym__statement] = STATE(4),
    [sym_command] = STATE(47),
    [sym__terminator] = STATE(4),
    [sym__word] = STATE(9),
    [sym_braced_block] = STATE(9),
    [sym_list_literal] = STATE(9),
    [sym_dict_literal] = STATE(9),
    [sym_subcommand] = STATE(9),
    [aux_sym_source_file_repeat1] = STATE(4),
    [aux_sym__terminator_token1] = ACTIONS(61),
    [anon_sym_SEMI] = ACTIONS(63),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(11),
    [sym_expansion] = ACTIONS(11),
    [sym_bare_word] = ACTIONS(13),
    [anon_sym_LBRACE] = ACTIONS(15),
    [anon_sym_RBRACE] = ACTIONS(65),
    [sym_quoted_string] = ACTIONS(11),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [6] = {
    [sym__statement] = STATE(2),
    [sym_command] = STATE(46),
    [sym__terminator] = STATE(2),
    [sym__word] = STATE(9),
    [sym_braced_block] = STATE(9),
    [sym_list_literal] = STATE(9),
    [sym_dict_literal] = STATE(9),
    [sym_subcommand] = STATE(9),
    [aux_sym_source_file_repeat1] = STATE(2),
    [ts_builtin_sym_end] = ACTIONS(67),
    [aux_sym__terminator_token1] = ACTIONS(55),
    [anon_sym_SEMI] = ACTIONS(57),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(11),
    [sym_expansion] = ACTIONS(11),
    [sym_bare_word] = ACTIONS(13),
    [anon_sym_LBRACE] = ACTIONS(15),
    [sym_quoted_string] = ACTIONS(11),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [7] = {
    [sym__statement] = STATE(2),
    [sym_command] = STATE(49),
    [sym__terminator] = STATE(2),
    [sym__word] = STATE(9),
    [sym_braced_block] = STATE(9),
    [sym_list_literal] = STATE(9),
    [sym_dict_literal] = STATE(9),
    [sym_subcommand] = STATE(9),
    [aux_sym_source_file_repeat1] = STATE(2),
    [aux_sym__terminator_token1] = ACTIONS(55),
    [anon_sym_SEMI] = ACTIONS(57),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(11),
    [sym_expansion] = ACTIONS(11),
    [sym_bare_word] = ACTIONS(13),
    [anon_sym_LBRACE] = ACTIONS(15),
    [anon_sym_RBRACE] = ACTIONS(69),
    [sym_quoted_string] = ACTIONS(11),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [8] = {
    [sym__word] = STATE(42),
    [sym_braced_block] = STATE(42),
    [sym_list_literal] = STATE(42),
    [sym_dict_literal] = STATE(42),
    [sym_subcommand] = STATE(42),
    [aux_sym_command_repeat1] = STATE(11),
    [ts_builtin_sym_end] = ACTIONS(71),
    [aux_sym__terminator_token1] = ACTIONS(71),
    [anon_sym_SEMI] = ACTIONS(73),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(75),
    [sym_expansion] = ACTIONS(75),
    [sym_bare_word] = ACTIONS(77),
    [anon_sym_LBRACE] = ACTIONS(15),
    [anon_sym_RBRACE] = ACTIONS(71),
    [sym_quoted_string] = ACTIONS(75),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [9] = {
    [sym__word] = STATE(42),
    [sym_braced_block] = STATE(42),
    [sym_list_literal] = STATE(42),
    [sym_dict_literal] = STATE(42),
    [sym_subcommand] = STATE(42),
    [aux_sym_command_repeat1] = STATE(8),
    [ts_builtin_sym_end] = ACTIONS(79),
    [aux_sym__terminator_token1] = ACTIONS(79),
    [anon_sym_SEMI] = ACTIONS(81),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(75),
    [sym_expansion] = ACTIONS(75),
    [sym_bare_word] = ACTIONS(77),
    [anon_sym_LBRACE] = ACTIONS(15),
    [anon_sym_RBRACE] = ACTIONS(79),
    [sym_quoted_string] = ACTIONS(75),
    [anon_sym_LPAREN] = ACTIONS(17),
    [anon_sym_POUND_LBRACE] = ACTIONS(19),
    [anon_sym_LBRACK] = ACTIONS(21),
  },
  [10] = {
    [sym__word] = STATE(10),
    [sym_braced_block] = STATE(10),
    [sym_list_literal] = STATE(10),
    [sym_dict_literal] = STATE(10),
    [sym_subcommand] = STATE(10),
    [aux_sym_list_literal_repeat1] = STATE(10),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(83),
    [sym_expansion] = ACTIONS(83),
    [sym_bare_word] = ACTIONS(86),
    [anon_sym_LBRACE] = ACTIONS(89),
    [anon_sym_RBRACE] = ACTIONS(92),
    [sym_quoted_string] = ACTIONS(83),
    [anon_sym_LPAREN] = ACTIONS(94),
    [aux_sym_list_literal_token1] = ACTIONS(83),
    [anon_sym_RPAREN] = ACTIONS(92),
    [anon_sym_POUND_LBRACE] = ACTIONS(97),
    [anon_sym_LBRACK] = ACTIONS(100),
    [anon_sym_RBRACK] = ACTIONS(92),
  },
  [11] = {
    [sym__word] = STATE(42),
    [sym_braced_block] = STATE(42),
    [sym_list_literal] = STATE(42),
    [sym_dict_literal] = STATE(42),
    [sym_subcommand] = STATE(42),
    [aux_sym_command_repeat1] = STATE(11),
    [ts_builtin_sym_end] = ACTIONS(103),
    [aux_sym__terminator_token1] = ACTIONS(103),
    [anon_sym_SEMI] = ACTIONS(105),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(107),
    [sym_expansion] = ACTIONS(107),
    [sym_bare_word] = ACTIONS(110),
    [anon_sym_LBRACE] = ACTIONS(113),
    [anon_sym_RBRACE] = ACTIONS(103),
    [sym_quoted_string] = ACTIONS(107),
    [anon_sym_LPAREN] = ACTIONS(116),
    [anon_sym_POUND_LBRACE] = ACTIONS(119),
    [anon_sym_LBRACK] = ACTIONS(122),
  },
  [12] = {
    [sym__word] = STATE(13),
    [sym_braced_block] = STATE(13),
    [sym_list_literal] = STATE(13),
    [sym_dict_literal] = STATE(13),
    [sym_subcommand] = STATE(13),
    [aux_sym_list_literal_repeat1] = STATE(13),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(125),
    [sym_expansion] = ACTIONS(125),
    [sym_bare_word] = ACTIONS(127),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(125),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(125),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
    [anon_sym_RBRACK] = ACTIONS(137),
  },
  [13] = {
    [sym__word] = STATE(10),
    [sym_braced_block] = STATE(10),
    [sym_list_literal] = STATE(10),
    [sym_dict_literal] = STATE(10),
    [sym_subcommand] = STATE(10),
    [aux_sym_list_literal_repeat1] = STATE(10),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(139),
    [sym_expansion] = ACTIONS(139),
    [sym_bare_word] = ACTIONS(141),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(139),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(139),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
    [anon_sym_RBRACK] = ACTIONS(143),
  },
  [14] = {
    [sym__word] = STATE(10),
    [sym_braced_block] = STATE(10),
    [sym_list_literal] = STATE(10),
    [sym_dict_literal] = STATE(10),
    [sym_subcommand] = STATE(10),
    [aux_sym_list_literal_repeat1] = STATE(10),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(139),
    [sym_expansion] = ACTIONS(139),
    [sym_bare_word] = ACTIONS(141),
    [anon_sym_LBRACE] = ACTIONS(129),
    [anon_sym_RBRACE] = ACTIONS(145),
    [sym_quoted_string] = ACTIONS(139),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(139),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [15] = {
    [sym__word] = STATE(10),
    [sym_braced_block] = STATE(10),
    [sym_list_literal] = STATE(10),
    [sym_dict_literal] = STATE(10),
    [sym_subcommand] = STATE(10),
    [aux_sym_list_literal_repeat1] = STATE(10),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(139),
    [sym_expansion] = ACTIONS(139),
    [sym_bare_word] = ACTIONS(141),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(139),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(139),
    [anon_sym_RPAREN] = ACTIONS(147),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [16] = {
    [sym__word] = STATE(14),
    [sym_braced_block] = STATE(14),
    [sym_list_literal] = STATE(14),
    [sym_dict_literal] = STATE(14),
    [sym_subcommand] = STATE(14),
    [aux_sym_list_literal_repeat1] = STATE(14),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(149),
    [sym_expansion] = ACTIONS(149),
    [sym_bare_word] = ACTIONS(151),
    [anon_sym_LBRACE] = ACTIONS(129),
    [anon_sym_RBRACE] = ACTIONS(153),
    [sym_quoted_string] = ACTIONS(149),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(149),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [17] = {
    [sym__word] = STATE(21),
    [sym_braced_block] = STATE(21),
    [sym_list_literal] = STATE(21),
    [sym_dict_literal] = STATE(21),
    [sym_subcommand] = STATE(21),
    [aux_sym_list_literal_repeat1] = STATE(21),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(155),
    [sym_expansion] = ACTIONS(155),
    [sym_bare_word] = ACTIONS(157),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(155),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(155),
    [anon_sym_RPAREN] = ACTIONS(159),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [18] = {
    [sym__word] = STATE(15),
    [sym_braced_block] = STATE(15),
    [sym_list_literal] = STATE(15),
    [sym_dict_literal] = STATE(15),
    [sym_subcommand] = STATE(15),
    [aux_sym_list_literal_repeat1] = STATE(15),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(161),
    [sym_expansion] = ACTIONS(161),
    [sym_bare_word] = ACTIONS(163),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(161),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(161),
    [anon_sym_RPAREN] = ACTIONS(165),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [19] = {
    [sym__word] = STATE(22),
    [sym_braced_block] = STATE(22),
    [sym_list_literal] = STATE(22),
    [sym_dict_literal] = STATE(22),
    [sym_subcommand] = STATE(22),
    [aux_sym_list_literal_repeat1] = STATE(22),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(167),
    [sym_expansion] = ACTIONS(167),
    [sym_bare_word] = ACTIONS(169),
    [anon_sym_LBRACE] = ACTIONS(129),
    [anon_sym_RBRACE] = ACTIONS(171),
    [sym_quoted_string] = ACTIONS(167),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(167),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [20] = {
    [sym__word] = STATE(23),
    [sym_braced_block] = STATE(23),
    [sym_list_literal] = STATE(23),
    [sym_dict_literal] = STATE(23),
    [sym_subcommand] = STATE(23),
    [aux_sym_list_literal_repeat1] = STATE(23),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(173),
    [sym_expansion] = ACTIONS(173),
    [sym_bare_word] = ACTIONS(175),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(173),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(173),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
    [anon_sym_RBRACK] = ACTIONS(177),
  },
  [21] = {
    [sym__word] = STATE(10),
    [sym_braced_block] = STATE(10),
    [sym_list_literal] = STATE(10),
    [sym_dict_literal] = STATE(10),
    [sym_subcommand] = STATE(10),
    [aux_sym_list_literal_repeat1] = STATE(10),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(139),
    [sym_expansion] = ACTIONS(139),
    [sym_bare_word] = ACTIONS(141),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(139),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(139),
    [anon_sym_RPAREN] = ACTIONS(179),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [22] = {
    [sym__word] = STATE(10),
    [sym_braced_block] = STATE(10),
    [sym_list_literal] = STATE(10),
    [sym_dict_literal] = STATE(10),
    [sym_subcommand] = STATE(10),
    [aux_sym_list_literal_repeat1] = STATE(10),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(139),
    [sym_expansion] = ACTIONS(139),
    [sym_bare_word] = ACTIONS(141),
    [anon_sym_LBRACE] = ACTIONS(129),
    [anon_sym_RBRACE] = ACTIONS(181),
    [sym_quoted_string] = ACTIONS(139),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(139),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
  },
  [23] = {
    [sym__word] = STATE(10),
    [sym_braced_block] = STATE(10),
    [sym_list_literal] = STATE(10),
    [sym_dict_literal] = STATE(10),
    [sym_subcommand] = STATE(10),
    [aux_sym_list_literal_repeat1] = STATE(10),
    [sym_comment] = ACTIONS(3),
    [sym_line_continuation] = ACTIONS(3),
    [sym_variable] = ACTIONS(139),
    [sym_expansion] = ACTIONS(139),
    [sym_bare_word] = ACTIONS(141),
    [anon_sym_LBRACE] = ACTIONS(129),
    [sym_quoted_string] = ACTIONS(139),
    [anon_sym_LPAREN] = ACTIONS(131),
    [aux_sym_list_literal_token1] = ACTIONS(139),
    [anon_sym_POUND_LBRACE] = ACTIONS(133),
    [anon_sym_LBRACK] = ACTIONS(135),
    [anon_sym_RBRACK] = ACTIONS(183),
  },
};

static const uint16_t ts_small_parse_table[] = {
  [0] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(187), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(185), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [21] = 3,
    ACTIONS(191), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(189), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [42] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(195), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(193), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [63] = 3,
    ACTIONS(199), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(197), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [84] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(203), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(201), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [105] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(207), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(205), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [126] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(211), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(209), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [147] = 3,
    ACTIONS(211), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(209), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [168] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(215), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(213), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [189] = 3,
    ACTIONS(203), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(201), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [210] = 3,
    ACTIONS(219), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(217), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [231] = 3,
    ACTIONS(195), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(193), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [252] = 3,
    ACTIONS(187), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(185), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [273] = 3,
    ACTIONS(207), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(205), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [294] = 3,
    ACTIONS(215), 1,
      sym_bare_word,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(213), 11,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      aux_sym_list_literal_token1,
      anon_sym_RPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
      anon_sym_RBRACK,
  [315] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(219), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(217), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [336] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(199), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(197), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [357] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(223), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(221), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [378] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(227), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(225), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [399] = 3,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
    ACTIONS(191), 2,
      anon_sym_SEMI,
      sym_bare_word,
    ACTIONS(189), 10,
      ts_builtin_sym_end,
      aux_sym__terminator_token1,
      sym_variable,
      sym_expansion,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
      sym_quoted_string,
      anon_sym_LPAREN,
      anon_sym_POUND_LBRACE,
      anon_sym_LBRACK,
  [420] = 5,
    ACTIONS(67), 1,
      ts_builtin_sym_end,
    ACTIONS(229), 1,
      aux_sym__terminator_token1,
    ACTIONS(231), 1,
      anon_sym_SEMI,
    STATE(41), 1,
      sym__terminator,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
  [437] = 5,
    ACTIONS(229), 1,
      aux_sym__terminator_token1,
    ACTIONS(231), 1,
      anon_sym_SEMI,
    ACTIONS(233), 1,
      anon_sym_RBRACE,
    STATE(41), 1,
      sym__terminator,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
  [454] = 5,
    ACTIONS(229), 1,
      aux_sym__terminator_token1,
    ACTIONS(231), 1,
      anon_sym_SEMI,
    ACTIONS(235), 1,
      ts_builtin_sym_end,
    STATE(41), 1,
      sym__terminator,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
  [471] = 5,
    ACTIONS(59), 1,
      anon_sym_RBRACE,
    ACTIONS(229), 1,
      aux_sym__terminator_token1,
    ACTIONS(231), 1,
      anon_sym_SEMI,
    STATE(41), 1,
      sym__terminator,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
  [488] = 5,
    ACTIONS(69), 1,
      anon_sym_RBRACE,
    ACTIONS(229), 1,
      aux_sym__terminator_token1,
    ACTIONS(231), 1,
      anon_sym_SEMI,
    STATE(41), 1,
      sym__terminator,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
  [505] = 5,
    ACTIONS(229), 1,
      aux_sym__terminator_token1,
    ACTIONS(231), 1,
      anon_sym_SEMI,
    ACTIONS(237), 1,
      anon_sym_RBRACE,
    STATE(41), 1,
      sym__terminator,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
  [522] = 4,
    ACTIONS(229), 1,
      aux_sym__terminator_token1,
    ACTIONS(231), 1,
      anon_sym_SEMI,
    STATE(41), 1,
      sym__terminator,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
  [536] = 2,
    ACTIONS(239), 1,
      ts_builtin_sym_end,
    ACTIONS(3), 2,
      sym_comment,
      sym_line_continuation,
};

static const uint32_t ts_small_parse_table_map[] = {
  [SMALL_STATE(24)] = 0,
  [SMALL_STATE(25)] = 21,
  [SMALL_STATE(26)] = 42,
  [SMALL_STATE(27)] = 63,
  [SMALL_STATE(28)] = 84,
  [SMALL_STATE(29)] = 105,
  [SMALL_STATE(30)] = 126,
  [SMALL_STATE(31)] = 147,
  [SMALL_STATE(32)] = 168,
  [SMALL_STATE(33)] = 189,
  [SMALL_STATE(34)] = 210,
  [SMALL_STATE(35)] = 231,
  [SMALL_STATE(36)] = 252,
  [SMALL_STATE(37)] = 273,
  [SMALL_STATE(38)] = 294,
  [SMALL_STATE(39)] = 315,
  [SMALL_STATE(40)] = 336,
  [SMALL_STATE(41)] = 357,
  [SMALL_STATE(42)] = 378,
  [SMALL_STATE(43)] = 399,
  [SMALL_STATE(44)] = 420,
  [SMALL_STATE(45)] = 437,
  [SMALL_STATE(46)] = 454,
  [SMALL_STATE(47)] = 471,
  [SMALL_STATE(48)] = 488,
  [SMALL_STATE(49)] = 505,
  [SMALL_STATE(50)] = 522,
  [SMALL_STATE(51)] = 536,
};

static const TSParseActionEntry ts_parse_actions[] = {
  [0] = {.entry = {.count = 0, .reusable = false}},
  [1] = {.entry = {.count = 1, .reusable = false}}, RECOVER(),
  [3] = {.entry = {.count = 1, .reusable = true}}, SHIFT_EXTRA(),
  [5] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_source_file, 0, 0, 0),
  [7] = {.entry = {.count = 1, .reusable = true}}, SHIFT(6),
  [9] = {.entry = {.count = 1, .reusable = false}}, SHIFT(6),
  [11] = {.entry = {.count = 1, .reusable = true}}, SHIFT(9),
  [13] = {.entry = {.count = 1, .reusable = false}}, SHIFT(9),
  [15] = {.entry = {.count = 1, .reusable = true}}, SHIFT(5),
  [17] = {.entry = {.count = 1, .reusable = true}}, SHIFT(18),
  [19] = {.entry = {.count = 1, .reusable = true}}, SHIFT(16),
  [21] = {.entry = {.count = 1, .reusable = true}}, SHIFT(12),
  [23] = {.entry = {.count = 1, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0),
  [25] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(2),
  [28] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(2),
  [31] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(9),
  [34] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(9),
  [37] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(5),
  [40] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(18),
  [43] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(16),
  [46] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2, 0, 0), SHIFT_REPEAT(12),
  [49] = {.entry = {.count = 1, .reusable = true}}, SHIFT(7),
  [51] = {.entry = {.count = 1, .reusable = false}}, SHIFT(7),
  [53] = {.entry = {.count = 1, .reusable = true}}, SHIFT(31),
  [55] = {.entry = {.count = 1, .reusable = true}}, SHIFT(2),
  [57] = {.entry = {.count = 1, .reusable = false}}, SHIFT(2),
  [59] = {.entry = {.count = 1, .reusable = true}}, SHIFT(43),
  [61] = {.entry = {.count = 1, .reusable = true}}, SHIFT(4),
  [63] = {.entry = {.count = 1, .reusable = false}}, SHIFT(4),
  [65] = {.entry = {.count = 1, .reusable = true}}, SHIFT(30),
  [67] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_source_file, 1, 0, 0),
  [69] = {.entry = {.count = 1, .reusable = true}}, SHIFT(25),
  [71] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_command, 2, 0, 3),
  [73] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_command, 2, 0, 3),
  [75] = {.entry = {.count = 1, .reusable = true}}, SHIFT(42),
  [77] = {.entry = {.count = 1, .reusable = false}}, SHIFT(42),
  [79] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_command, 1, 0, 1),
  [81] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_command, 1, 0, 1),
  [83] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_list_literal_repeat1, 2, 0, 0), SHIFT_REPEAT(10),
  [86] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_list_literal_repeat1, 2, 0, 0), SHIFT_REPEAT(10),
  [89] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_list_literal_repeat1, 2, 0, 0), SHIFT_REPEAT(3),
  [92] = {.entry = {.count = 1, .reusable = true}}, REDUCE(aux_sym_list_literal_repeat1, 2, 0, 0),
  [94] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_list_literal_repeat1, 2, 0, 0), SHIFT_REPEAT(17),
  [97] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_list_literal_repeat1, 2, 0, 0), SHIFT_REPEAT(19),
  [100] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_list_literal_repeat1, 2, 0, 0), SHIFT_REPEAT(20),
  [103] = {.entry = {.count = 1, .reusable = true}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4),
  [105] = {.entry = {.count = 1, .reusable = false}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4),
  [107] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4), SHIFT_REPEAT(42),
  [110] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4), SHIFT_REPEAT(42),
  [113] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4), SHIFT_REPEAT(5),
  [116] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4), SHIFT_REPEAT(18),
  [119] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4), SHIFT_REPEAT(16),
  [122] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_command_repeat1, 2, 0, 4), SHIFT_REPEAT(12),
  [125] = {.entry = {.count = 1, .reusable = true}}, SHIFT(13),
  [127] = {.entry = {.count = 1, .reusable = false}}, SHIFT(13),
  [129] = {.entry = {.count = 1, .reusable = true}}, SHIFT(3),
  [131] = {.entry = {.count = 1, .reusable = true}}, SHIFT(17),
  [133] = {.entry = {.count = 1, .reusable = true}}, SHIFT(19),
  [135] = {.entry = {.count = 1, .reusable = true}}, SHIFT(20),
  [137] = {.entry = {.count = 1, .reusable = true}}, SHIFT(39),
  [139] = {.entry = {.count = 1, .reusable = true}}, SHIFT(10),
  [141] = {.entry = {.count = 1, .reusable = false}}, SHIFT(10),
  [143] = {.entry = {.count = 1, .reusable = true}}, SHIFT(29),
  [145] = {.entry = {.count = 1, .reusable = true}}, SHIFT(24),
  [147] = {.entry = {.count = 1, .reusable = true}}, SHIFT(26),
  [149] = {.entry = {.count = 1, .reusable = true}}, SHIFT(14),
  [151] = {.entry = {.count = 1, .reusable = false}}, SHIFT(14),
  [153] = {.entry = {.count = 1, .reusable = true}}, SHIFT(28),
  [155] = {.entry = {.count = 1, .reusable = true}}, SHIFT(21),
  [157] = {.entry = {.count = 1, .reusable = false}}, SHIFT(21),
  [159] = {.entry = {.count = 1, .reusable = true}}, SHIFT(27),
  [161] = {.entry = {.count = 1, .reusable = true}}, SHIFT(15),
  [163] = {.entry = {.count = 1, .reusable = false}}, SHIFT(15),
  [165] = {.entry = {.count = 1, .reusable = true}}, SHIFT(40),
  [167] = {.entry = {.count = 1, .reusable = true}}, SHIFT(22),
  [169] = {.entry = {.count = 1, .reusable = false}}, SHIFT(22),
  [171] = {.entry = {.count = 1, .reusable = true}}, SHIFT(33),
  [173] = {.entry = {.count = 1, .reusable = true}}, SHIFT(23),
  [175] = {.entry = {.count = 1, .reusable = false}}, SHIFT(23),
  [177] = {.entry = {.count = 1, .reusable = true}}, SHIFT(34),
  [179] = {.entry = {.count = 1, .reusable = true}}, SHIFT(35),
  [181] = {.entry = {.count = 1, .reusable = true}}, SHIFT(36),
  [183] = {.entry = {.count = 1, .reusable = true}}, SHIFT(37),
  [185] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_dict_literal, 3, 0, 0),
  [187] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_dict_literal, 3, 0, 0),
  [189] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_braced_block, 3, 0, 0),
  [191] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_braced_block, 3, 0, 0),
  [193] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_list_literal, 3, 0, 0),
  [195] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_list_literal, 3, 0, 0),
  [197] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_list_literal, 2, 0, 0),
  [199] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_list_literal, 2, 0, 0),
  [201] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_dict_literal, 2, 0, 0),
  [203] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_dict_literal, 2, 0, 0),
  [205] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_subcommand, 3, 0, 0),
  [207] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_subcommand, 3, 0, 0),
  [209] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_braced_block, 2, 0, 0),
  [211] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_braced_block, 2, 0, 0),
  [213] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_braced_block, 4, 0, 0),
  [215] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_braced_block, 4, 0, 0),
  [217] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_subcommand, 2, 0, 0),
  [219] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_subcommand, 2, 0, 0),
  [221] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym__statement, 2, 0, 0),
  [223] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym__statement, 2, 0, 0),
  [225] = {.entry = {.count = 1, .reusable = true}}, REDUCE(aux_sym_command_repeat1, 1, 0, 2),
  [227] = {.entry = {.count = 1, .reusable = false}}, REDUCE(aux_sym_command_repeat1, 1, 0, 2),
  [229] = {.entry = {.count = 1, .reusable = true}}, SHIFT(41),
  [231] = {.entry = {.count = 1, .reusable = false}}, SHIFT(41),
  [233] = {.entry = {.count = 1, .reusable = true}}, SHIFT(32),
  [235] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_source_file, 2, 0, 0),
  [237] = {.entry = {.count = 1, .reusable = true}}, SHIFT(38),
  [239] = {.entry = {.count = 1, .reusable = true}},  ACCEPT_INPUT(),
};

#ifdef __cplusplus
extern "C" {
#endif
#ifdef TREE_SITTER_HIDE_SYMBOLS
#define TS_PUBLIC
#elif defined(_WIN32)
#define TS_PUBLIC __declspec(dllexport)
#else
#define TS_PUBLIC __attribute__((visibility("default")))
#endif

TS_PUBLIC const TSLanguage *tree_sitter_lcl(void) {
  static const TSLanguage language = {
    .version = LANGUAGE_VERSION,
    .symbol_count = SYMBOL_COUNT,
    .alias_count = ALIAS_COUNT,
    .token_count = TOKEN_COUNT,
    .external_token_count = EXTERNAL_TOKEN_COUNT,
    .state_count = STATE_COUNT,
    .large_state_count = LARGE_STATE_COUNT,
    .production_id_count = PRODUCTION_ID_COUNT,
    .field_count = FIELD_COUNT,
    .max_alias_sequence_length = MAX_ALIAS_SEQUENCE_LENGTH,
    .parse_table = &ts_parse_table[0][0],
    .small_parse_table = ts_small_parse_table,
    .small_parse_table_map = ts_small_parse_table_map,
    .parse_actions = ts_parse_actions,
    .symbol_names = ts_symbol_names,
    .field_names = ts_field_names,
    .field_map_slices = ts_field_map_slices,
    .field_map_entries = ts_field_map_entries,
    .symbol_metadata = ts_symbol_metadata,
    .public_symbol_map = ts_symbol_map,
    .alias_map = ts_non_terminal_alias_map,
    .alias_sequences = &ts_alias_sequences[0][0],
    .lex_modes = ts_lex_modes,
    .lex_fn = ts_lex,
    .primary_state_ids = ts_primary_state_ids,
  };
  return &language;
}
#ifdef __cplusplus
}
#endif
