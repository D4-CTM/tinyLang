#pragma once
#include "AST/baseNode.hpp"
#include "AST/expressions/baseExpr.hpp"
#include "AST/statements/baseStmt.hpp"
#include "lexer.hpp"
#include <memory>

using NodePtr = std::unique_ptr<INode>;
using ExprPtr = std::unique_ptr<IExpr>;
using StmtPtr = std::unique_ptr<IStmt>;

class Parser {
public:
  Parser(Lexer &lexer) : lexer(lexer), tkn(lexer.nextToken()) {}

  [[nodiscard]]
  inline NodePtr parse() {
    auto p = program();
    expect(TokenId::END_OF_FILE);
    return p;
  }

private:
  inline void nextToken() { tkn = lexer.nextToken(); }

  [[nodiscard]]
  NodePtr program();

  [[nodiscard]]
  StmtPtr assign();

  [[nodiscard]]
  ExprPtr expr();

  [[nodiscard]]
  ExprPtr term();

  [[nodiscard]]
  ExprPtr fact();

  void expect(TokenId expected);

  constexpr SourceLocation loc() { return {tkn.line, tkn.col}; }

  Lexer& lexer;
  Token tkn;
};
