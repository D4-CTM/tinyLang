#include "printVisitor.hpp"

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



void AstPrinter::visitStringLiteral(const StringLiteralNode &v){
    pad() << "StringLiteral (" << v.value << ")\n";
  }

void AstPrinter::visitIdentExpr(const IdentExprNode &v) {
  pad() << "IdentExpr (" << v.name << ")\n";
}

void AstPrinter::visitBinaryExpr(const BinaryExprNode &v) {
  pad() << "BinaryExpr (" << identifyBinaryOp(v.op) << ")\n";
  depth += 2;
  visit(*v.left);
  visit(*v.right);
  depth -= 2;
}

void AstPrinter::visitUnaryExpr(const UnaryExprNode &v) {
  pad() << "UnaryExpr (" << identifyUnaryOp(v.op) << ")\n";
  depth += 2;
  visit(*v.expr);
  depth -= 2;
}

void AstPrinter::visitCallExpr(const CallExprNode &v) {
  pad() << "CallExpr (" << v.name << ")\n";
  depth += 2;
  for (auto &it : v.exprs) {
    visit(*it);
  }
  depth -= 2;
}
