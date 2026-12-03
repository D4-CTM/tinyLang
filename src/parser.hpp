#pragma once
#include "AST/baseNode.hpp"
#include "AST/expressions/baseExprNode.hpp"
#include "lexer.hpp"
#include <memory>

using INodePtr = std::unique_ptr<INode>;
using ExprNodePtr = std::unique_ptr<IExpr>;

class Parser {
public:
  Parser(Lexer &lexer) : lexer(lexer), tkn(lexer.nextToken()) {}

  [[nodiscard]]
  inline INodePtr parse() {
    auto p = program();
    expect(TokenId::END_OF_FILE);
    return p;
  }

private:
  inline void nextToken() { tkn = lexer.nextToken(); }

  [[nodiscard]]
  INodePtr program();

  [[nodiscard]]
  INodePtr assign();

  [[nodiscard]]
  ExprNodePtr expr();

  [[nodiscard]]
  ExprNodePtr term();

  [[nodiscard]]
  ExprNodePtr fact();

  void expect(TokenId expected);

  constexpr SourceLocation loc() { return {tkn.line, tkn.col}; }

  Lexer& lexer;
  Token tkn;
};
