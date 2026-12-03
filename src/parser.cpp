#include "parser.hpp"
#include "AST/baseNode.hpp"
#include "AST/expressions/binaryExpr.hpp"
#include "AST/expressions/floatLiteral.hpp"
#include "AST/expressions/identExpr.hpp"
#include "AST/expressions/intLiteral.hpp"
#include "AST/programNodes.hpp"
#include "AST/statements/assignStmt.hpp"
#include "lexer.hpp"
#include <cmath>
#include <cstdio>
#include <format>
#include <memory>
#include <stdexcept>
#include <string>

void Parser::expect(TokenId expected) {
  if (tkn.token != expected) {
    throw std::runtime_error(std::format(
        "Expected: {0}. Received: {1}. At [{2}:{3}]", tokenToString(expected),
        tokenToString(tkn.token), tkn.line, tkn.col));
  }

  nextToken();
}

NodePtr Parser::program() {
  auto loc_ = loc();
  ItemsVector items;
  items.push_back(assign());
  while (tkn.token != TokenId::END_OF_FILE) {
    items.push_back(assign());
  }

  return std::make_unique<ProgramNode>(loc_, std::move(items));
}

StmtPtr Parser::assign() {
  SourceLocation loc_ = loc();
  if (tkn.token != TokenId::IDENTIFIER) {
      expect(TokenId::IDENTIFIER);
  }

  std::string name = tkn.data;
  nextToken();
  expect(TokenId::EQUAL);
  auto ex = expr();
  expect(TokenId::SEMICOLON);

  return std::make_unique<AssignStmt>(loc_, name, std::move(ex));
}

ExprPtr Parser::expr() {
  SourceLocation loc_ = loc();
  auto lhs = term();
  while (tkn.token == TokenId::PLUS) {
    BinaryOp op = BinaryOp::OpAdd;
    nextToken();
    auto rhs = term();
    lhs =
        std::make_unique<BinaryExpr>(loc_, op, std::move(lhs), std::move(rhs));
  }

  return lhs;
}

ExprPtr Parser::term() {
  SourceLocation loc_ = loc();
  auto lhs = fact();
  while (tkn.token == TokenId::STAR) {
    BinaryOp op = BinaryOp::OpMul;
    nextToken();
    auto rhs = fact();
    lhs =
        std::make_unique<BinaryExpr>(loc_, op, std::move(lhs), std::move(rhs));
  }

  return lhs;
}

ExprPtr Parser::fact() {
  SourceLocation loc_ = loc();
  switch (tkn.token) {
  case TokenId::IDENTIFIER: {
    auto ident = std::make_unique<IdentExpr>(loc_, tkn.data);
    nextToken();
    return ident;
  }

  case TokenId::DECIMAL_FLOAT_CONSTANT: {
    auto flt = std::make_unique<FloatLiteralNode>(loc_, std::stof(tkn.data));
    nextToken();
    return flt;
  }

  case TokenId::DECIMAL_INTEGER_CONSTANT: {
    auto intg = std::make_unique<IntLiteralNode>(loc_, std::stoi(tkn.data));
    nextToken();
    return intg;
  }

  case TokenId::OPEN_PARENTHESIS: {
    nextToken();
    auto ex = expr();
    expect(TokenId::CLOSE_PARENTHESIS);
    return ex;
  }

  default:
    throw std::runtime_error(std::format(
        R"(Invalid token '{0}' at [{1}:{2}]. Expected:
- NUMERIC VALUE
- IDENTIFIER
- OPEN_PARENTHESIS '(')",
        tkn.data, tkn.line, tkn.col));
  }
}
