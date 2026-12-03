#pragma once

#include "baseExprNode.hpp"

class FloatLiteralNode final : public IExpr {
public:
  static constexpr NodeKind kind = NodeKind::FloatLiteral;
  const float value;

  explicit FloatLiteralNode(SourceLocation loc, float value)
      : IExpr(kind, loc), value(value) {}
};
