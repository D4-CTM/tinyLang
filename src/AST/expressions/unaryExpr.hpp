#pragma once

#include "baseExpr.hpp"
#include <memory>

class UnaryExpr final : public IExpr {
public:
  static constexpr NodeKind kind = NodeKind::UnaryExpr;
  const std::unique_ptr<IExpr> expr;
  const UnaryOp op;

  explicit UnaryExpr(SourceLocation loc, UnaryOp op,
                         std::unique_ptr<IExpr> expr)
      : IExpr(kind, loc), expr(std::move(expr)), op(op) {}
};
