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

(defgroup lcl nil
  "Support for Lcl (Lexical Command Language)."
  :group 'languages)

(defcustom lcl-ts-mode-indent-offset 4
  "Number of spaces for each indentation level in `lcl-ts-mode'."
  :type 'integer
  :safe 'integerp
  :group 'lcl)

;; Font-lock feature levels:
;; Level 1: comments, strings
;; Level 2: keywords, builtins
;; Level 3: functions, variables
;; Level 4: operators, numbers, brackets

(defvar lcl-ts-mode--font-lock-rules
  (treesit-font-lock-rules
   :language 'lcl
   :feature 'comment
   '((comment) @font-lock-comment-face)

   :language 'lcl
   :feature 'string
   '((quoted_string) @font-lock-string-face)

   :language 'lcl
   :feature 'keyword
   '(((bare_word) @font-lock-keyword-face
      (:match "^\\(proc\\|lambda\\|return\\|let\\|var\\|set!\\|if\\|else\\|cond\\|case\\|while\\|for\\|foreach\\|break\\|continue\\|namespace\\|load\\|eval\\|subst\\|quasiquote\\|catch\\|error\\)$"
              @font-lock-keyword-face)))

   :language 'lcl
   :feature 'builtin
   '(((bare_word) @font-lock-builtin-face
      (:match "^\\(puts\\|print\\|list\\|dict\\|len\\|get\\|put\\|del\\|has\\?\\|ref\\|cell\\?\\|same\\?\\|same-binding\\?\\|int\\|float\\|int\\?\\|float\\?\\|string\\?\\|list\\?\\|dict\\?\\|proc\\?\\|apply\\|arity\\)$"
              @font-lock-builtin-face)))

   :language 'lcl
   :feature 'function
   '((command name: (bare_word) @font-lock-function-call-face)
     ;; Namespace-qualified functions like Test::suite
     ((bare_word) @font-lock-function-call-face
      (:match "^[A-Z][A-Za-z0-9_]*::" @font-lock-function-call-face)))

   :language 'lcl
   :feature 'variable
   '((variable) @font-lock-variable-use-face
     (expansion) @font-lock-variable-use-face)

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
     ;; Indent inside braced blocks
     ((parent-is "braced_block") parent-bol ,lcl-ts-mode-indent-offset)
     ;; Indent inside subcommands (multiline)
     ((parent-is "subcommand") parent-bol ,lcl-ts-mode-indent-offset)
     ;; Indent inside list literals
     ((parent-is "list_literal") parent-bol ,lcl-ts-mode-indent-offset)
     ;; Indent inside dict literals
     ((parent-is "dict_literal") parent-bol ,lcl-ts-mode-indent-offset)
     ;; Closing braces align with parent
     ((node-is "}") parent-bol 0)
     ((node-is "]") parent-bol 0)
     ((node-is ")") parent-bol 0)
     ;; Default: no indent
     (no-node parent-bol 0)))
  "Tree-sitter indentation rules for Lcl.")

;;;###autoload
(define-derived-mode lcl-ts-mode prog-mode "Lcl"
  "Major mode for editing Lcl files, powered by tree-sitter.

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
                (function variable)        ; Level 3
                (number operator constant bracket))) ; Level 4

  ;; Indentation
  (setq-local treesit-simple-indent-rules lcl-ts-mode--indent-rules)

  ;; Navigation (for imenu, etc.)
  (setq-local treesit-defun-type-regexp "command")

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
