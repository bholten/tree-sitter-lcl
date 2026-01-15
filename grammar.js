/**
 * @file Lexical Command Language (Lcl) is an embeddable Tcl-like extension language with lexical scoping.
 * @author Brennan Holten <bholten@protonmail.ch>
 * @license MIT
 */

/// <reference types="tree-sitter-cli/dsl" />
// @ts-check

export default grammar({
  name: "lcl",

  externals: $ => [
    $._braced_content,  // balanced content between { }
  ],

  extras: $ => [
    /[ \t]+/,           // horizontal whitespace only (newlines are significant)
    $.comment,
    $.line_continuation,
  ],

  rules: {
    source_file: $ => seq(
      repeat($._statement),
      optional($.command),  // last command may lack terminator
    ),

    _statement: $ => choice(
      seq($.command, $._terminator),
      $._terminator,
    ),

    command: $ => prec.right(seq(
      field("name", $._word),
      repeat(field("arg", $._word)),
    )),

    // Terminator: newlines or single semicolon (not ;;, which starts a comment)
    _terminator: _ => choice(/\n+/, ';'),

    comment: _ => token(seq(';;', /[^\n]*/)),
    line_continuation: _ => token(seq('\\', /\r?\n/)),

    _word: $ => choice(
      $.subcommand,
      $.braced_block,
      $.quoted_string,
      $.list_literal,
      $.dict_literal,
      $.variable,
      $.expansion,
      $.bare_word,
    ),

    // $x, $ns::x, $a::b::c::deep, ${braced}
    variable: _ => token(choice(
      seq(
        '$',
        /[A-Za-z_][A-Za-z0-9_]*/,
        repeat(seq('::', /[A-Za-z_][A-Za-z0-9_]*/))
      ),
      seq('${', /[^}]+/, '}')
    )),

    // @$var expansion operator
    expansion: _ => token(seq(
      '@$',
      /[A-Za-z_][A-Za-z0-9_]*/
    )),

    // bare words (identifiers, operators like +, ==, *, namespaces like List::push)
    bare_word: _ => token(choice(
      // namespaced identifiers (must come before plain identifier)
      seq(
        /[A-Za-z_][A-Za-z0-9_]*/,
        repeat1(seq('::', /[A-Za-z_][A-Za-z0-9_]*/))
      ),
      // plain identifier (with ? and ! for predicates like empty?, set!)
      /[A-Za-z_][A-Za-z0-9_?!-]*/,
      // numbers (including negative)
      /-?\d+(\.\d+)?/,
      // operators
      /[+\-*\/%<>=!|&^~]+/,
      // file paths and other unquoted words (fallback)
      /[^\s\[\]\{\}\(\)";$@\n]+/,
    )),

    // { ... } : literal block (no substitution)
    // Uses external scanner to handle nested braces
    braced_block: $ => seq('{', optional($._braced_content), '}'),

    // " ... " : string with possible escapes
    // v1: opaque - no internal $var or [...] parsing
    quoted_string: _ => token(seq('"', repeat(choice(/\\./, /[^"\\]+/)), '"')),

    // (...) list literal
    list_literal: $ => seq('(', repeat($._word), ')'),

    // #{ ... } dict literal
    dict_literal: $ => seq('#{', repeat($._word), '}'),

    // [ ... ] subcommand
    subcommand: $ => seq('[', repeat($._word), ']'),
  }
});
