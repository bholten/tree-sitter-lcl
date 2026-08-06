;;; lcl-ts-mode.el --- Major mode for Lcl using tree-sitter -*- lexical-binding: t -*-

;; Copyright (C) 2024 Brennan Holten
;; Author: Brennan Holten <bholten@protonmail.ch>
;; Version: 0.1.0
;; Package-Requires: ((emacs "29.1"))
;; Keywords: languages, lcl, tree-sitter
;; URL: https://github.com/mazzilabs/lcl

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
;;                '(lcl "https://github.com/mazzilabs/lcl" "master" "src"))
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

(defvar lcl-ts-mode--font-lock-rules
  (treesit-font-lock-rules
   :language 'lcl
   :feature 'comment
   '((comment) @font-lock-comment-face)

   :language 'lcl
   :feature 'string
   '((quoted_string) @font-lock-string-face)

   ;; NOTE: with the default :override nil, EARLIER rules win in Emacs
   ;; (the reverse of highlights.scm's convention), so definitions come
   ;; first and the generic function rule comes last.

   ;; proc/macro/lambda: defined name and parameters.  The @_def/@_lambda
   ;; helper captures are not faces, so Emacs ignores them; they only feed
   ;; the :match/:equal predicates.
   :language 'lcl
   :feature 'definition
   '(((command
       name: (bare_word) @_def
       :anchor
       arg: (bare_word) @font-lock-function-name-face)
      (:match "^\\(proc\\|macro\\)$" @_def))
     ((command
       name: (bare_word) @_def
       :anchor
       arg: (bare_word)
       :anchor
       arg: (braced_block
             (command (bare_word) @font-lock-variable-name-face)))
      (:match "^\\(proc\\|macro\\)$" @_def))
     ((command
       name: (bare_word) @_lambda
       :anchor
       arg: (braced_block
             (command (bare_word) @font-lock-variable-name-face)))
      (:equal "lambda" @_lambda))
     ((subcommand
       (bare_word) @_lambda
       :anchor
       (braced_block
        (command (bare_word) @font-lock-variable-name-face)))
      (:equal "lambda" @_lambda)))

   :language 'lcl
   :feature 'keyword
   '(((bare_word) @font-lock-keyword-face
      (:match "^\\(proc\\|macro\\|lambda\\|return\\|let\\|var\\|set!\\|if\\|else\\|cond\\|case\\|while\\|for\\|foreach\\|break\\|continue\\|namespace\\|load\\|eval\\|subst\\|quasiquote\\|catch\\|error\\)$"
              @font-lock-keyword-face)))

   :language 'lcl
   :feature 'builtin
   '(((bare_word) @font-lock-builtin-face
      (:match "^\\(puts\\|print\\|list\\|dict\\|len\\|get\\|put\\|del\\|has\\?\\|ref\\|cell\\?\\|same\\?\\|same-binding\\?\\|int\\|float\\|int\\?\\|float\\?\\|string\\?\\|list\\?\\|dict\\?\\|proc\\?\\|apply\\|arity\\)$"
              @font-lock-builtin-face)))

   :language 'lcl
   :feature 'number
   '(((bare_word) @font-lock-number-face
      (:match "^-?[0-9]+\\(\\.[0-9]+\\)?$" @font-lock-number-face)))

   :language 'lcl
   :feature 'operator
   '(((bare_word) @font-lock-operator-face
      (:match "^\\(\\+\\|-\\|\\*\\|/\\|%\\|==\\|!=\\|<\\|>\\|<=\\|>=\\|->\\|->>\\|!\\|&&\\|||\\|&\\||\\|\\^\\|~\\)$"
              @font-lock-operator-face)))

   :language 'lcl
   :feature 'constant
   '(((bare_word) @font-lock-constant-face
      (:match "^\\(true\\|false\\)$" @font-lock-constant-face)))

   :language 'lcl
   :feature 'function
   '((command name: (bare_word) @font-lock-function-call-face)
     ;; First word inside [...] is a command name too
     (subcommand :anchor (bare_word) @font-lock-function-call-face)
     ;; Namespace-qualified functions like Test::suite
     ((bare_word) @font-lock-function-call-face
      (:match "^[A-Z][A-Za-z0-9_]*::" @font-lock-function-call-face)))

   :language 'lcl
   :feature 'variable
   '((variable) @font-lock-variable-use-face
     (expansion) @font-lock-variable-use-face)

   :language 'lcl
   :feature 'bracket
   '((braced_block "{" @font-lock-bracket-face)
     (braced_block "}" @font-lock-bracket-face)
     (subcommand "[" @font-lock-bracket-face)
     (subcommand "]" @font-lock-bracket-face)
     (list_literal "(" @font-lock-bracket-face)
     (list_literal ")" @font-lock-bracket-face)
     (dict_literal "#{" @font-lock-bracket-face)
     (dict_literal "}" @font-lock-bracket-face)))
  "Tree-sitter font-lock rules for Lcl.")

(defvar lcl-ts-mode--indent-rules
  `((lcl
     ;; Closing delimiters align with the line that opened them
     ((node-is "}") parent-bol 0)
     ((node-is "]") parent-bol 0)
     ((node-is ")") parent-bol 0)

     ;; Inside braced blocks: indent from parent
     ((parent-is "braced_block") parent-bol ,lcl-ts-mode-indent-offset)

     ;; Inside subcommands (multiline [...])
     ((parent-is "subcommand") parent-bol ,lcl-ts-mode-indent-offset)

     ;; Inside list literals (multiline (...))
     ((parent-is "list_literal") parent-bol ,lcl-ts-mode-indent-offset)

     ;; Inside dict literals (multiline #{...})
     ((parent-is "dict_literal") parent-bol ,lcl-ts-mode-indent-offset)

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
    ;; kebab-case (same-binding?), namespace paths (a::b)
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
  "Return non-nil if NODE is a command defining a proc or macro."
  (let ((name (treesit-node-child-by-field-name node "name")))
    (and name
         (member (treesit-node-text name t) '("proc" "macro")))))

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
                (number operator constant bracket))) ; Level 4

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

  ;; Navigation - only proc/macro definitions count as defuns
  (setq-local treesit-defun-type-regexp
              (cons (rx bos "command" eos) #'lcl-ts-mode--defun-p))

  ;; Simple imenu support for proc definitions
  (setq-local treesit-simple-imenu-settings
              '(("Proc/Macro" "\\`command\\'" nil
                 (lambda (node)
                   (let ((name-node (treesit-node-child-by-field-name node "name")))
                     (when (and name-node
                                (member (treesit-node-text name-node) '("proc" "macro")))
                       ;; Return the second child (proc/macro name)
                       (let ((proc-name (treesit-node-child node 1)))
                         (when proc-name
                           (treesit-node-text proc-name)))))))))

  ;; Enable tree-sitter features
  (treesit-major-mode-setup))

;;;###autoload
(add-to-list 'auto-mode-alist '("\\.lcl\\'" . lcl-ts-mode))

;; Register the grammar source for easy installation
;;;###autoload
(add-to-list 'treesit-language-source-alist
             '(lcl "https://github.com/mazzilabs/lcl" "master" "src"))

(provide 'lcl-ts-mode)
;;; lcl-ts-mode.el ends here
