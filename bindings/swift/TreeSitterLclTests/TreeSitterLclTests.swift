import XCTest
import SwiftTreeSitter
import TreeSitterLcl

final class TreeSitterLclTests: XCTestCase {
    func testCanLoadGrammar() throws {
        let parser = Parser()
        let language = Language(language: tree_sitter_lcl())
        XCTAssertNoThrow(try parser.setLanguage(language),
                         "Error loading Lexical Command Language grammar")
    }
}
