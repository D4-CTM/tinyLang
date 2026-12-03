#include "printVisitor.hpp"
#include <variant>

const char *identifyBinaryOp(BinaryOp op) {
  switch (op) {
  case BinaryOp::OpAdd:
    return "+";
  case BinaryOp::OpSub:
    return "-";
  case BinaryOp::OpMul:
    return "*";
  case BinaryOp::OpDiv:
    return "/";
  default:
    return "Unknown";
  }
}

const char *identifyUnaryOp(UnaryOp op) {
  switch (op) {
  case UnaryOp::OpMinus:
    return "-";
  case UnaryOp::OpNot:
    return "!";
  default:
    return "Unknown";
  }
}

void AstPrinter::visitProgram(const ProgramNode &v) {
  for (auto &it : v.items) {
    visit(*it);
  }
}

void AstPrinter::visitIntLiteral(const IntLiteralNode &v) {
  pad() << "IntLiteral (" << v.value << ")\n";
}

void AstPrinter::visitFloatLiteral(const FloatLiteralNode &v) {
  pad() << "FloatLiteral (" << v.value << ")\n";
}

void AstPrinter::visitBoolLiteral(const BoolLiteralNode &v) {
  pad() << "BoolLiteral (" << v.value << ")\n";
}

void AstPrinter::visitStringLiteral(const StringLiteralNode &v) {
  pad() << "StringLiteral (" << v.value << ")\n";
}

void AstPrinter::visitIdentExpr(const IdentExpr &v) {
  pad() << "IdentExpr (" << v.name << ")\n";
}

void AstPrinter::visitBinaryExpr(const BinaryExpr &v) {
  pad() << "BinaryExpr (" << identifyBinaryOp(v.op) << ")\n";
  depth += 2;
  visit(*v.left);
  visit(*v.right);
  depth -= 2;
}

void AstPrinter::visitUnaryExpr(const UnaryExpr &v) {
  pad() << "UnaryExpr (" << identifyUnaryOp(v.op) << ")\n";
  depth += 2;
  visit(*v.expr);
  depth -= 2;
}

void AstPrinter::visitCallExpr(const CallExpr &v) {
  pad() << "CallExpr (" << v.name << ")\n";
  depth += 2;
  for (auto &itm : v.exprs) {
    visit(*itm);
  }
  depth -= 2;
}

void AstPrinter::visitAssignStmt(const AssignStmt &v) {
  pad() << "Assigning (" << v.name << ")\n";
  depth += 2;
  visit(*v.value);
  depth -= 2;
}

void AstPrinter::visitVarDeclStmt(const VarDeclStmt &v) {
  pad() << "Variable Declaration\n";
  depth += 2;
  pad() << "Type: " << identifyDataType(v.type) << '\n';
  pad() << "Name: " << v.name << '\n';
  if (v.init.has_value()) {
      visit(*v.init.value());
  }
  depth -= 2;
}
