#pragma once

#include "baseExprNode.hpp"

class BoolLiteralNode final : public IExpr {
public:
  static constexpr NodeKind kind = NodeKind::BoolLiteral;
  const bool value;

  explicit BoolLiteralNode(SourceLocation loc, bool value)
      : IExpr(kind, loc), value(value) {}
};
