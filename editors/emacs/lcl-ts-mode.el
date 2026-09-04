;;; lcl-ts-mode.el --- Major mode for Lcl using tree-sitter -*- lexical-binding: t -*-

;; Copyright (C) 2024-2026 Brennan Holten
;; Author: Brennan Holten <bholten@protonmail.ch>
;; Version: 0.2.0
;; Package-Requires: ((emacs "29.1"))
;; Keywords: languages, lcl, tree-sitter
;; URL: https://github.com/bholten/tree-sitter-lcl

;;; Commentary:

;; This package provides a major mode for editing Lcl (Lexical Command Language)
;; files using tree-sitter for syntax highlighting and parsing.
;;
;; Requirements:
;; - Emacs 29.1+ (built-in tree-sitter support)
;; - tree-sitter-lcl grammar installed
;;
;; Installation of grammar:
;;   (add-to-list 'treesit-language-source-alist
;;                '(lcl "https://github.com/bholten/tree-sitter-lcl"))
;;   (treesit-install-language-grammar 'lcl)
;;
;; Usage:
;;   (require 'lcl-ts-mode)
;;   ;; .lcl files will automatically use lcl-ts-mode

;;; Code:

(require 'treesit)
(require 'elec-pair)

(defgroup lcl nil
  "Support for Lcl (Lexical Command Language)."
  :group 'languages)

(defcustom lcl-ts-mode-indent-offset 4
  "Number of spaces for each indentation level in `lcl-ts-mode'."
  :type 'integer
  :safe 'integerp
  :group 'lcl)

(defcustom lcl-ts-mode-electric-pairs t
  "If non-nil, enable automatic pairing of brackets in `lcl-ts-mode'."
  :type 'boolean
  :group 'lcl)

;; Font-lock feature levels:
;; Level 1: comments, strings
;; Level 2: keywords, builtins
;; Level 3: definitions, functions, variables
;; Level 4: operators, numbers, brackets

(defvar lcl-ts-mode--keywords
  '("let" "var" "set!" "namespace" "catch" "isolate"
    "eval" "eval_at" "subst" "quasiquote" "macroexpand"
    "proc" "lambda" "macro" "return"
    "if" "else" "cond" "case"
    "while" "for" "foreach" "repeat" "break" "continue"
    "import" "load" "require"
    "and" "or" "not")
  "Special forms highlighted as keywords.")

(defvar lcl-ts-mode--builtins
  '("puts" "list" "dict" "len" "get" "put" "del" "put!" "del!"
    "has?" "empty?" "ref" "repr" "type" "apply" "arity" "getvar" "gensym"
    "error" "exit" "assert" "assert_eq" "assert_neq"
    "int" "float" "int?" "float?" "number?" "string?" "list?" "dict?"
    "proc?" "cell?" "opaque?" "same?" "not-same?"
    "binding-cell" "same-binding?")
  "Core C procs highlighted as builtins.")

(defvar lcl-ts-mode--operators
  '("+" "-" "*" "/" "%" "==" "!=" "<" ">" "<=" ">=" "->" "->>")
  "Prefix operators.")

(defun lcl-ts-mode--words-regexp (words)
  "Return an anchored regexp matching exactly one of WORDS."
  (concat "\\`" (regexp-opt words) "\\'"))

(defvar lcl-ts-mode--font-lock-rules
  (treesit-font-lock-rules
   ;; NOTE: with the default :override nil, EARLIER rules win in Emacs
   ;; (the reverse of highlights.scm's convention), so definitions come
   ;; first and the generic function rule comes last.  Only leaf nodes
   ;; are captured, so string/variable/subcommand nesting never fights.

   ;; proc/macro/lambda: defined name and parameters; let/var/set!
   ;; and foreach bound names; namespace/import names.  The @_def
   ;; helper captures are not faces, so Emacs ignores them; they only
   ;; feed the :match/:equal predicates.
   :language 'lcl
   :feature 'definition
   '(((command
       name: (bare_word) @_def
       :anchor
       arg: (bare_word) @font-lock-function-name-face)
      (:match "\\`\\(?:proc\\|macro\\)\\'" @_def))
     ((command
       name: (bare_word) @_def
       :anchor
       arg: (bare_word)
       :anchor
       arg: (braced_block
             (command
              [(bare_word) @font-lock-variable-name-face
               (list_literal :anchor (bare_word) @font-lock-variable-name-face)])))
      (:match "\\`\\(?:proc\\|macro\\)\\'" @_def))
     ((command
       name: (bare_word) @_lambda
       :anchor
       arg: (braced_block
             (command
              [(bare_word) @font-lock-variable-name-face
               (list_literal :anchor (bare_word) @font-lock-variable-name-face)])))
      (:equal "lambda" @_lambda))
     ((subcommand
       name: (bare_word) @_lambda
       :anchor
       arg: (braced_block
             (command
              [(bare_word) @font-lock-variable-name-face
               (list_literal :anchor (bare_word) @font-lock-variable-name-face)])))
      (:equal "lambda" @_lambda))
     ((command
       name: (bare_word) @_bind
       :anchor
       arg: (bare_word) @font-lock-variable-name-face)
      (:match "\\`\\(?:let\\|var\\|set!\\|foreach\\)\\'" @_bind))
     ((command
       name: (bare_word) @_ns
       :anchor
       arg: (bare_word) @font-lock-type-face)
      (:match "\\`\\(?:namespace\\|import\\)\\'" @_ns)))

   :language 'lcl
   :feature 'keyword
   `(((bare_word) @font-lock-keyword-face
      (:match ,(lcl-ts-mode--words-regexp lcl-ts-mode--keywords)
              @font-lock-keyword-face)))

   :language 'lcl
   :feature 'builtin
   `(((bare_word) @font-lock-builtin-face
      (:match ,(lcl-ts-mode--words-regexp lcl-ts-mode--builtins)
              @font-lock-builtin-face)))

   :language 'lcl
   :feature 'number
   '((number) @font-lock-number-face)

   :language 'lcl
   :feature 'operator
   `(((bare_word) @font-lock-operator-face
      (:match ,(lcl-ts-mode--words-regexp lcl-ts-mode--operators)
              @font-lock-operator-face)))

   :language 'lcl
   :feature 'function
   '((command name: (bare_word) @font-lock-function-call-face)
     ;; First word inside [...] is a command name too
     (subcommand name: (bare_word) @font-lock-function-call-face)
     ;; Qualified names anywhere: List::push, geom::double, ::odd?
     ((bare_word) @font-lock-function-call-face
      (:match "\\`\\(?:::[A-Za-z_]\\|[A-Za-z_][A-Za-z0-9_?!-]*::\\)"
              @font-lock-function-call-face)))

   :language 'lcl
   :feature 'variable
   '((variable) @font-lock-variable-use-face
     (expansion "@" @font-lock-misc-punctuation-face)
     (unquote ["," ",,"] @font-lock-misc-punctuation-face))

   :language 'lcl
   :feature 'comment
   '(((comment) @font-lock-doc-face
      (:match "\\`;;;" @font-lock-doc-face))
     (comment) @font-lock-comment-face)

   :language 'lcl
   :feature 'string
   '((quoted_string "\"" @font-lock-string-face)
     (string_content) @font-lock-string-face
     (escape_sequence) @font-lock-escape-face
     (braced_literal) @font-lock-string-face)

   :language 'lcl
   :feature 'bracket
   '((braced_block ["{" "}"] @font-lock-bracket-face)
     (subcommand ["[" "]"] @font-lock-bracket-face)
     (list_literal ["(" ")"] @font-lock-bracket-face)
     (dict_literal ["#{" "}"] @font-lock-bracket-face)))
  "Tree-sitter font-lock rules for Lcl.")

(defun lcl-ts-mode--first-arg (parent)
  "Return the node that continuation lines inside PARENT align with.
For a command or [subcommand] that is its first argument; for a list or
dict literal its first element.  Nil when there is none."
  (pcase (treesit-node-type parent)
    ((or "command" "subcommand") (treesit-node-child-by-field-name parent "arg"))
    ((or "list_literal" "dict_literal") (treesit-node-child parent 0 t))))

(defun lcl-ts-mode--align-with-first-arg-p (_node parent _bol)
  "Non-nil when PARENT has an argument on the same line as its opener.
Clojure-style: `[-> x' followed by continuation lines aligns them
under `x'; `[list' alone on its line falls back to a plain offset."
  (let ((arg (lcl-ts-mode--first-arg parent)))
    (and arg
         (= (line-number-at-pos (treesit-node-start arg))
            (line-number-at-pos (treesit-node-start parent))))))

(defun lcl-ts-mode--first-arg-anchor (_node parent _bol)
  "Anchor: the start of PARENT's first argument."
  (treesit-node-start (lcl-ts-mode--first-arg parent)))

(defvar lcl-ts-mode--indent-rules
  `((lcl
     ;; Closing delimiters align with the line that opened them
     ((node-is "}") parent-bol 0)
     ((node-is "]") parent-bol 0)
     ((node-is ")") parent-bol 0)

     ;; Never re-indent the inside of a multi-line string or an opaque
     ;; brace literal: the text is data
     ((parent-is "quoted_string") no-indent 0)
     ((node-is "braced_literal") no-indent 0)

     ;; Inside braced blocks: indent from parent
     ((parent-is "braced_block") parent-bol ,lcl-ts-mode-indent-offset)

     ;; Continuation arguments of [subcommands], (lists), #{dicts} and
     ;; backslash-continued commands align with the first argument when
     ;; it shares the opener's line (Clojure style):
     ;;
     ;;   puts [-> [List::range 0 10]
     ;;            {List::map [lambda {x} { * $x 3 }]}]
     ;;
     ;; otherwise they take one indent step from the opener's line.
     ((and (parent-is "\\`\\(?:subcommand\\|list_literal\\|dict_literal\\|command\\)\\'")
           lcl-ts-mode--align-with-first-arg-p)
      lcl-ts-mode--first-arg-anchor 0)
     ((parent-is "\\`\\(?:subcommand\\|list_literal\\|dict_literal\\|command\\)\\'")
      parent-bol ,lcl-ts-mode-indent-offset)

     ;; Commands at top level or continuation
     ((parent-is "source_file") column-0 0)

     ;; Default: preserve current indentation
     (no-node parent-bol 0)))
  "Tree-sitter indentation rules for Lcl.")

;; Electric pair configuration for Lcl
(defvar lcl-ts-mode--electric-pairs
  '((?{ . ?})
    (?\[ . ?\])
    (?\( . ?\))
    (?\" . ?\"))
  "Electric pairs for `lcl-ts-mode'.")

(defvar lcl-ts-mode--electric-text-pairs
  '((?{ . ?})
    (?\[ . ?\])
    (?\( . ?\)))
  "Electric pairs for use inside strings and comments in `lcl-ts-mode'.
Does not include quotes, as auto-pairing quotes inside strings is
usually unwanted.")

(defun lcl-ts-mode--electric-pair-inhibit (char)
  "Return non-nil if electric pair should be inhibited for CHAR.
Inhibits pairing inside comments and strings, but allows string
delimiters to pair normally."
  (and (not (eq char ?\"))  ; Always allow quote pairing
       (or (nth 3 (syntax-ppss))   ; inside string
           (nth 4 (syntax-ppss))))) ; inside comment

(defun lcl-ts-mode--post-self-insert ()
  "Handle special insertions after self-insert.
When inserting newline after {, auto-indent and position cursor."
  (when (and (eq last-command-event ?\n)
             (save-excursion
               (forward-line -1)
               (looking-at-p ".*{[ \t]*$")))
    ;; We just pressed enter after a {
    ;; If the next char is }, add a blank line between
    (when (looking-at-p "[ \t]*}")
      (save-excursion
        (newline)
        (indent-according-to-mode)))
    (indent-according-to-mode)))

(defvar lcl-ts-mode-map
  (let ((map (make-sparse-keymap)))
    ;; Add any Lcl-specific keybindings here
    map)
  "Keymap for `lcl-ts-mode'.")

(defvar lcl-ts-mode-syntax-table
  (let ((table (make-syntax-table)))
    ;; ;; starts a comment (two-char sequence), newline ends it.
    ;; A single ; keeps punctuation syntax (it is a command terminator).
    (modify-syntax-entry ?\; ". 12" table)
    (modify-syntax-entry ?\n ">" table)
    ;; Identifier extras: predicates (empty?), mutators (set!),
    ;; kebab-case (max-len), namespace paths (a::b)
    (modify-syntax-entry ?\? "_" table)
    (modify-syntax-entry ?! "_" table)
    (modify-syntax-entry ?- "_" table)
    (modify-syntax-entry ?: "_" table)
    table)
  "Syntax table for `lcl-ts-mode'.
Picked up by `define-derived-mode'; makes `syntax-ppss' (and thus
comment/string detection, M-;, electric-pair inhibition) understand
Lcl's ;; comments.")

(defun lcl-ts-mode--defun-p (node)
  "Return non-nil if NODE is a command defining a proc, macro or namespace."
  (let ((name (treesit-node-child-by-field-name node "name")))
    (and name
         (member (treesit-node-text name t) '("proc" "macro" "namespace")))))

(defun lcl-ts-mode--defun-name (node)
  "Return the defined name of definition command NODE, or nil."
  (when (lcl-ts-mode--defun-p node)
    (let ((args (treesit-node-children node t)))
      (when (> (length args) 1)
        (treesit-node-text (nth 1 args) t)))))

(defun lcl-ts-mode--imenu-p (kind)
  "Return a predicate for imenu entries whose keyword is KIND."
  (lambda (node)
    (let ((name (treesit-node-child-by-field-name node "name")))
      (and name (equal (treesit-node-text name t) kind)))))

;;;###autoload
(define-derived-mode lcl-ts-mode prog-mode "Lcl"
  "Major mode for editing Lcl files, powered by tree-sitter.

Features:
- Syntax highlighting via tree-sitter
- Smart indentation for blocks and multiline constructs
- Electric pairing of brackets and braces
- Comment support (;; style)

\\{lcl-ts-mode-map}"
  :group 'lcl

  (unless (treesit-ready-p 'lcl)
    (error "Tree-sitter grammar for Lcl is not available"))

  ;; Tree-sitter setup
  (treesit-parser-create 'lcl)

  ;; Comments
  (setq-local comment-start ";; ")
  (setq-local comment-end "")
  (setq-local comment-start-skip ";;+[ \t]*")

  ;; Font-lock
  (setq-local treesit-font-lock-settings lcl-ts-mode--font-lock-rules)
  (setq-local treesit-font-lock-feature-list
              '((comment string)           ; Level 1
                (keyword builtin)          ; Level 2
                (definition function variable) ; Level 3
                (number operator bracket))) ; Level 4

  ;; Indentation
  (setq-local treesit-simple-indent-rules lcl-ts-mode--indent-rules)
  (setq-local indent-tabs-mode nil)  ; Use spaces, not tabs
  (setq-local tab-width lcl-ts-mode-indent-offset)

  ;; Electric features
  (when lcl-ts-mode-electric-pairs
    (setq-local electric-pair-pairs lcl-ts-mode--electric-pairs)
    (setq-local electric-pair-text-pairs lcl-ts-mode--electric-text-pairs)
    (setq-local electric-pair-inhibit-predicate #'lcl-ts-mode--electric-pair-inhibit)
    (electric-pair-local-mode 1))

  ;; Electric indent
  (setq-local electric-indent-chars
              (append '(?\n ?\} ?\] ?\)) electric-indent-chars))

  ;; Post-insert hook for smart newline handling
  (add-hook 'post-self-insert-hook #'lcl-ts-mode--post-self-insert nil t)

  ;; Navigation - proc/macro/namespace definitions count as defuns
  (setq-local treesit-defun-type-regexp
              (cons (rx bos "command" eos) #'lcl-ts-mode--defun-p))
  (setq-local treesit-defun-name-function #'lcl-ts-mode--defun-name)

  ;; imenu: procs, macros and namespaces
  (setq-local treesit-simple-imenu-settings
              `(("Proc" "\\`command\\'" ,(lcl-ts-mode--imenu-p "proc")
                 lcl-ts-mode--defun-name)
                ("Macro" "\\`command\\'" ,(lcl-ts-mode--imenu-p "macro")
                 lcl-ts-mode--defun-name)
                ("Namespace" "\\`command\\'" ,(lcl-ts-mode--imenu-p "namespace")
                 lcl-ts-mode--defun-name)))

  ;; Enable tree-sitter features
  (treesit-major-mode-setup))

;;;###autoload
(add-to-list 'auto-mode-alist '("\\.lcl\\'" . lcl-ts-mode))

;; Register the grammar source for easy installation.  Autoloads run
;; before `treesit' is loaded, so defer until it is.
;;;###autoload
(with-eval-after-load 'treesit
  (add-to-list 'treesit-language-source-alist
               '(lcl "https://github.com/bholten/tree-sitter-lcl")))

(provide 'lcl-ts-mode)
;;; lcl-ts-mode.el ends here
