package tree_sitter_lcl_test

import (
	"testing"

	tree_sitter "github.com/tree-sitter/go-tree-sitter"
	tree_sitter_lcl "github.com/mazzilabs/lcl/bindings/go"
)

func TestCanLoadGrammar(t *testing.T) {
	language := tree_sitter.NewLanguage(tree_sitter_lcl.Language())
	if language == nil {
		t.Errorf("Error loading Lexical Command Language grammar")
	}
}
