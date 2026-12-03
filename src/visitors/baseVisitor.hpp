#pragma once

#include "../AST/baseNode.hpp"
#include "../AST/expressions/binaryExpr.hpp"
#include "../AST/expressions/boolLiteral.hpp"
#include "../AST/expressions/callExpr.hpp"
#include "../AST/expressions/floatLiteral.hpp"
#include "../AST/expressions/identExpr.hpp"
#include "../AST/expressions/intLiteral.hpp"
#include "../AST/expressions/stringLiteral.hpp"
#include "../AST/expressions/unaryExpr.hpp"
#include "../AST/programNodes.hpp"
#include "../AST/statements/assignStmt.hpp"
#include "../AST/statements/varDeclStmt.hpp"
#include <stdexcept>

template <class R> class Visitor {
public:
  virtual ~Visitor() = default;

  R visit(const INode &n) {
    switch (n.kind()) {
    case NodeKind::IntLiteral:
      return visitIntLiteral(n.as<IntLiteralNode>());
    case NodeKind::FloatLiteral:
      return visitFloatLiteral(n.as<FloatLiteralNode>());
    case NodeKind::BoolLiteral:
      return visitBoolLiteral(n.as<BoolLiteralNode>());
    case NodeKind::StringLiteral:
      return visitStringLiteral(n.as<StringLiteralNode>());
    case NodeKind::IdentExpr:
      return visitIdentExpr(n.as<IdentExpr>());
    case NodeKind::BinaryExpr:
      return visitBinaryExpr(n.as<BinaryExpr>());
    case NodeKind::UnaryExpr:
      return visitUnaryExpr(n.as<UnaryExpr>());
    case NodeKind::CallExpr:
      return visitCallExpr(n.as<CallExpr>());
    case NodeKind::Assign:
      return visitAssignStmt(n.as<AssignStmt>());
    case NodeKind::VarDecl:
      return visitVarDeclStmt(n.as<VarDeclStmt>());
    case NodeKind::Program:
      return visitProgram(n.as<ProgramNode>());
    default:
      throw std::logic_error("unknown node kind");
    }
  }

  virtual R visitIntLiteral(const IntLiteralNode &) = 0;
  virtual R visitFloatLiteral(const FloatLiteralNode &) = 0;
  virtual R visitBoolLiteral(const BoolLiteralNode &) = 0;
  virtual R visitStringLiteral(const StringLiteralNode &) = 0;
  virtual R visitIdentExpr(const IdentExpr &) = 0;
  virtual R visitBinaryExpr(const BinaryExpr &) = 0;
  virtual R visitUnaryExpr(const UnaryExpr &) = 0;
  virtual R visitCallExpr(const CallExpr &) = 0;

  virtual R visitAssignStmt(const AssignStmt &) = 0;
  virtual R visitVarDeclStmt(const VarDeclStmt &) = 0;

  virtual R visitProgram(const ProgramNode &) = 0;
};
