; Lcl syntax highlighting queries

; Comments
(comment) @comment

; Strings
(quoted_string) @string
(braced_block) @string.special

; Variables
(variable) @variable

; Expansion operator (@$var)
(expansion) @variable.parameter

; Keywords - command names that are language constructs
(command
  name: (bare_word) @keyword
  (#any-of? @keyword
    "proc" "lambda" "return"
    "let" "var" "set!"
    "if" "else" "cond" "case"
    "while" "for" "foreach" "break" "continue"
    "namespace" "load"
    "eval" "subst" "quasiquote"
    "catch" "error"))

; Built-in functions
(command
  name: (bare_word) @function.builtin
  (#any-of? @function.builtin
    "puts" "print" "list" "dict" "len" "get" "put" "del" "has?"
    "ref" "cell?" "same?" "same-binding?"
    "int" "float" "int?" "float?" "string?" "list?" "dict?" "proc?"
    "apply" "arity"))

; Namespace-qualified names (e.g., Test::suite, List::push)
(command
  name: (bare_word) @function
  (#match? @function "^[A-Z][A-Za-z0-9_]*::"))

; Other command names (user-defined procs)
(command
  name: (bare_word) @function)

; Operators
(bare_word) @operator
(#any-of? @operator
  "+" "-" "*" "/" "%"
  "==" "!=" "<" ">" "<=" ">="
  "->" "->>"
  "!" "&&" "||" "&" "|" "^" "~")

; Numbers
(bare_word) @number
(#match? @number "^-?[0-9]+(\\.[0-9]+)?$")

; Boolean-like values
(bare_word) @constant.builtin
(#any-of? @constant.builtin "true" "false" "else")

; List and dict literals
(list_literal) @punctuation.bracket
(dict_literal) @punctuation.bracket

; Subcommand brackets
(subcommand "[" @punctuation.bracket)
(subcommand "]" @punctuation.bracket)
