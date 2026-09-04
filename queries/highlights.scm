; Lcl syntax highlighting queries.
;
; nvim/zed convention: when several patterns capture the same node, the
; LAST pattern wins, so the specific overrides (keywords, definitions)
; come last.  editors/emacs/lcl-ts-mode.el mirrors these rules with the
; opposite ordering (earlier wins); keep the two in sync.

;; Comments (`;;;` runs are doc comments)
(comment) @comment
((comment) @comment.documentation
 (#match? @comment.documentation "^;;;"))

;; Strings: "..." is a template with $var and [cmd] substitution;
;; {...} that cannot be code is a literal.
(quoted_string "\"" @string)
(string_content) @string
(escape_sequence) @string.escape
(braced_literal) @string

;; Numeric literals (typed at compile time)
(number) @number

;; $name, ${qualified::name}
(variable) @variable

;; Word prefixes: @word spreads a list, ,word / ,,word unquote in a
;; quasiquote template.
(expansion "@" @punctuation.special)
(unquote ["," ",,"] @punctuation.special)

;; Delimiters
(braced_block ["{" "}"] @punctuation.bracket)
(subcommand ["[" "]"] @punctuation.bracket)
(list_literal ["(" ")"] @punctuation.bracket)
(dict_literal ["#{" "}"] @punctuation.bracket)

;; === GENERAL MATCHES (less specific, applied first) ===

;; The first word of a command or [subcommand] is a call
(command name: (bare_word) @function)
(subcommand name: (bare_word) @function)

;; Qualified names anywhere: List::push, geom::double, ::odd?
((bare_word) @function
 (#match? @function "^(::[A-Za-z_]|[A-Za-z_][A-Za-z0-9_?!-]*::)"))

;; === SPECIFIC MATCHES (override the general ones) ===

;; Prefix operators
((bare_word) @operator
 (#any-of? @operator
   "+" "-" "*" "/" "%"
   "==" "!=" "<" ">" "<=" ">="
   "->" "->>"))

;; Core builtins (C procs registered by the interpreter)
((bare_word) @function.builtin
 (#any-of? @function.builtin
   "puts" "list" "dict" "len" "get" "put" "del" "put!" "del!"
   "has?" "empty?" "ref" "repr" "type" "apply" "arity" "getvar" "gensym"
   "error" "exit" "assert" "assert_eq" "assert_neq"
   "int" "float" "int?" "float?" "number?" "string?" "list?" "dict?"
   "proc?" "cell?" "opaque?" "same?" "not-same?"
   "binding-cell" "same-binding?"))

;; Special forms
((bare_word) @keyword.operator
 (#any-of? @keyword.operator "and" "or" "not"))

((bare_word) @keyword.conditional
 (#any-of? @keyword.conditional "if" "else" "cond" "case"))

((bare_word) @keyword.repeat
 (#any-of? @keyword.repeat "while" "for" "foreach" "repeat" "break" "continue"))

((bare_word) @keyword.return
 (#eq? @keyword.return "return"))

((bare_word) @keyword.import
 (#any-of? @keyword.import "import" "load" "require"))

((bare_word) @keyword.function
 (#any-of? @keyword.function "proc" "lambda" "macro"))

((bare_word) @keyword
 (#any-of? @keyword
   "let" "var" "set!" "namespace" "catch" "isolate"
   "eval" "eval_at" "subst" "quasiquote" "macroexpand"))

;; === DEFINITIONS ===
;; These re-capture the keyword (rather than using a helper capture) so
;; the tree-sitter CLI, which keeps only one match per contested node,
;; still colors the keyword.

;; proc/macro: the defined name is a function
(command
  name: (bare_word) @keyword.function
  (#any-of? @keyword.function "proc" "macro")
  .
  arg: (bare_word) @function)

;; proc/macro: words in the params block are parameters; an optional
;; parameter is written (name default)
(command
  name: (bare_word) @keyword.function
  (#any-of? @keyword.function "proc" "macro")
  .
  arg: (bare_word)
  .
  arg: (braced_block
    (command
      [(bare_word) @variable.parameter
       (list_literal . (bare_word) @variable.parameter)])))

;; lambda {params} {body}, as a command or inside [...]
(command
  name: (bare_word) @keyword.function
  (#eq? @keyword.function "lambda")
  .
  arg: (braced_block
    (command
      [(bare_word) @variable.parameter
       (list_literal . (bare_word) @variable.parameter)])))

(subcommand
  name: (bare_word) @keyword.function
  (#eq? @keyword.function "lambda")
  .
  arg: (braced_block
    (command
      [(bare_word) @variable.parameter
       (list_literal . (bare_word) @variable.parameter)])))

;; let/var/set!: the bound name
(command
  name: (bare_word) @keyword
  (#any-of? @keyword "let" "var" "set!")
  .
  arg: (bare_word) @variable)

;; foreach x (...) {...}
(command
  name: (bare_word) @keyword.repeat
  (#eq? @keyword.repeat "foreach")
  .
  arg: (bare_word) @variable)

;; namespace name {...}, import name ...
(command
  name: (bare_word) @keyword
  (#eq? @keyword "namespace")
  .
  arg: (bare_word) @module)

(command
  name: (bare_word) @keyword.import
  (#eq? @keyword.import "import")
  .
  arg: (bare_word) @module)
