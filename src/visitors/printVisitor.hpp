#pragma once

#include "baseVisitor.hpp"
#include <cstdint>
#include <iostream>
#include <ostream>

const char *identifyBinaryOp(BinaryOp op);

const char *identifyUnaryOp(UnaryOp op);

class AstPrinter final : public Visitor<void> {
private:
  std::uint8_t depth = 0;
  std::ostream &out;

  std::ostream &pad() {
    out << std::string(depth, ' ');
    return out;
  }

public:
  void visitProgram(const ProgramNode &v) override;

  AstPrinter(std::ostream &out) : out(out) {}

  void visitIntLiteral(const IntLiteralNode &v) override;

  void visitFloatLiteral(const FloatLiteralNode &v) override;

  void visitBoolLiteral(const BoolLiteralNode &v) override;

  void visitStringLiteral(const StringLiteralNode &v) override;

  void visitIdentExpr(const IdentExpr &v) override;

  void visitBinaryExpr(const BinaryExpr &v) override;

  void visitUnaryExpr(const UnaryExpr &v) override;

  void visitCallExpr(const CallExpr &v) override;

  void visitAssignStmt(const AssignStmt &) override;

  void visitVarDeclStmt(const VarDeclStmt &) override;
};
