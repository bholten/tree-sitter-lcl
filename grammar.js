/**
 * @file Lexical Command Language (Lcl) is an embeddable Tcl-like extension language with lexical scoping.
 * @author Brennan Holten <bholten@protonmail.ch>
 * @license MIT
 */

/// <reference types="tree-sitter-cli/dsl" />
// @ts-check

// The word grammar mirrors lcl-scan.c in the Lcl repository:
//
//   word  := '@'? ( '{'...'}' | '('...')' | '#{'...'}' | '"'...'"' | pieces )
//   piece := '$name' | '${qualname}' | '['...']' | literal text
//
// `$name` is POSIX-shaped ([A-Za-z_][A-Za-z0-9_]*, one segment); `-`,
// `?`, `!` end it.  `${qualname}` accepts segments of
// [A-Za-z_][A-Za-z0-9_?!-]* joined by `::`, with an optional leading
// `::`.  Binding names themselves are unrestricted bare words, so
// `let foo-bar 1` and `proc empty? {} {...}` are plain commands.
//
// Newlines and `;` terminate commands, except inside `[...]`, `(...)`
// and `#{...}` where both are ordinary whitespace.  `;;` starts a
// comment anywhere.
//
// Braces are literal text in Lcl.  This grammar parses their contents
// as statements (so proc bodies, loop bodies, etc. get full structure)
// unless the external scanner finds the contents cannot be Lcl code
// (unbalanced `[`/`(`/`"`), in which case the whole `{...}` is a
// single `braced_literal` token -- the same speculative-compile
// decision the Lcl compiler makes for every brace word.
//
// The external scanner (src/scanner.c) lexes bare_word, number,
// string_content, braced_literal, comment and every delimiter, keeping a
// stack of enclosing contexts: a comment inside a brace or bracket word
// ends at the delimiter that closes the word (`{;; note}` is a block
// holding a comment), because Lcl finds a word's extent before it looks
// for comments.

const NAME = /[A-Za-z_][A-Za-z0-9_]*/;
const REF_SEGMENT = /[A-Za-z_][A-Za-z0-9_?!-]*/;

export default grammar({
  name: "lcl",

  externals: $ => [
    $.bare_word,
    $.number,
    $.string_content,
    $.braced_literal,
    $.comment,
    '{', '}', '[', ']', '(', ')', '#{', '"',
  ],

  extras: $ => [
    /[ \t\r]+/,           // horizontal whitespace only (newlines are significant)
    $.comment,
    $.line_continuation,
  ],

  rules: {
    source_file: $ => seq(
      repeat($._statement),
      optional($.command),  // last command may lack a terminator
    ),

    _statement: $ => choice(
      seq($.command, $._sep),
      $._sep,
    ),

    command: $ => prec.right(seq(
      field("name", $._word),
      repeat(field("arg", $._word)),
    )),

    // Command separators.  A single `;` terminates; `;;` is a comment
    // (the lexer prefers the longer match).
    _sep: _ => choice('\n', ';'),

    line_continuation: _ => token(seq('\\', /\r?\n/)),

    _word: $ => choice(
      $.unquote,
      $.expansion,
      $._word_base,
    ),

    // `,word`, `,,word` -- quasiquote unquote markers.  Lcl's reader
    // treats the comma as literal text; quasiquote interprets it.
    unquote: $ => seq(choice(',', ',,'), $._word),

    // `@word` -- spread the word's list value as separate arguments.
    expansion: $ => seq('@', $._word_base),

    _word_base: $ => choice(
      $.subcommand,
      $.braced_block,
      $.braced_literal,
      $.quoted_string,
      $.list_literal,
      $.dict_literal,
      $.variable,
      $.number,
      $.bare_word,
    ),

    // $name (one simple segment) or ${qualname}
    variable: _ => token(choice(
      seq('$', NAME),
      seq(
        '${',
        optional('::'),
        REF_SEGMENT,
        repeat(seq('::', REF_SEGMENT)),
        '}',
      ),
    )),

    // { ... } whose contents parse as statements
    braced_block: $ => seq(
      '{',
      repeat($._statement),
      optional($.command),
      '}',
    ),

    // " ... " with $var, ${qualname} and [command] substitution
    quoted_string: $ => seq(
      '"',
      repeat(choice(
        $.string_content,
        $.escape_sequence,
        $.variable,
        $.subcommand,
      )),
      '"',
    ),

    // \n \t \\ \" \$ \[ ... plus \xHH and \ooo.  Backslash-newline is
    // a line continuation (an extra), not an escape.
    escape_sequence: _ => token(seq(
      '\\',
      choice(
        /x[0-9a-fA-F]{2}/,
        /[0-7]{1,3}/,
        /[^\n]/,
      ),
    )),

    // [ ... ] command substitution: newlines and `;` are whitespace
    subcommand: $ => seq(
      '[',
      repeat($._sep),
      optional(seq(
        field("name", $._word),
        repeat(choice(field("arg", $._word), $._sep)),
      )),
      ']',
    ),

    // ( ... ) list literal, desugars to [::list ...]
    list_literal: $ => seq('(', repeat(choice($._word, $._sep)), ')'),

    // #{ ... } dict literal, desugars to [::dict ...]
    dict_literal: $ => seq('#{', repeat(choice($._word, $._sep)), '}'),
  }
});
