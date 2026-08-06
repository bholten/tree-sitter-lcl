; Lcl syntax highlighting queries
; Note: In tree-sitter, LATER queries take precedence over earlier ones

; Comments
(comment) @comment

; Strings
(quoted_string) @string

; Punctuation - braces and brackets
(braced_block "{" @punctuation.bracket)
(braced_block "}" @punctuation.bracket)
(subcommand "[" @punctuation.bracket)
(subcommand "]" @punctuation.bracket)
(list_literal "(" @punctuation.bracket)
(list_literal ")" @punctuation.bracket)
(dict_literal "#{" @punctuation.bracket)
(dict_literal "}" @punctuation.bracket)

; Variables (work everywhere)
(variable) @variable

; Expansion operator (@$var)
(expansion) @variable.parameter

; === GENERAL MATCHES (less specific, applied first) ===

; Default: command names are functions
(command
  name: (bare_word) @function)

; First word inside [...] is a command name too
(subcommand . (bare_word) @function)

; === SPECIFIC MATCHES (more specific, override earlier) ===

; Numbers (anywhere)
((bare_word) @number
 (#match? @number "^-?[0-9]+(\\.[0-9]+)?$"))

; Operators (anywhere)
((bare_word) @operator
 (#any-of? @operator
   "+" "-" "*" "/" "%"
   "==" "!=" "<" ">" "<=" ">="
   "->" "->>"
   "!" "&&" "||" "&" "|" "^" "~"))

; Boolean/special constants
((bare_word) @constant.builtin
 (#any-of? @constant.builtin "true" "false"))

; Namespace-qualified names (e.g., Test::suite, List::push)
((bare_word) @function
 (#match? @function "^[A-Z][A-Za-z0-9_]*::"))

; Built-in functions (anywhere)
((bare_word) @function.builtin
 (#any-of? @function.builtin
   "puts" "print" "list" "dict" "len" "get" "put" "del" "has?"
   "ref" "cell?" "same?" "same-binding?"
   "int" "float" "int?" "float?" "string?" "list?" "dict?" "proc?"
   "apply" "arity"))

; Keywords (anywhere) - must come after the function queries to override them
((bare_word) @keyword
 (#any-of? @keyword
   "proc" "macro" "lambda" "return"
   "let" "var" "set!"
   "if" "else" "cond" "case"
   "while" "for" "foreach" "break" "continue"
   "namespace" "load"
   "eval" "subst" "quasiquote"
   "catch" "error"))

; proc/macro: the defined name is a function
(command
  name: (bare_word) @keyword
  (#any-of? @keyword "proc" "macro")
  .
  arg: (bare_word) @function)

; proc/macro: words in the params block are parameters, not commands
(command
  name: (bare_word) @keyword
  (#any-of? @keyword "proc" "macro")
  .
  arg: (bare_word)
  .
  arg: (braced_block
    (command
      (bare_word) @variable.parameter)))

; lambda as a command: lambda {params} {body}
(command
  name: (bare_word) @keyword
  (#eq? @keyword "lambda")
  .
  arg: (braced_block
    (command
      (bare_word) @variable.parameter)))

; lambda inside a subcommand: [lambda {params} {body}]
(subcommand
  (bare_word) @keyword
  (#eq? @keyword "lambda")
  .
  (braced_block
    (command
      (bare_word) @variable.parameter)))
