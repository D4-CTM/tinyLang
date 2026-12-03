#pragma once

#include "baseExprNode.hpp"

class IntLiteralNode final : public IExpr {
public:
  static constexpr NodeKind kind = NodeKind::IntLiteral;
  const int value;

  explicit IntLiteralNode(SourceLocation loc, int value)
      : IExpr(kind, loc), value(value) {}
};
