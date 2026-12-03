#pragma once

#include "baseExprNode.hpp"
#include <memory>

class BinaryExprNode final : public IExpr {
public:
  static constexpr NodeKind kind = NodeKind::BinaryExpr;
  const std::unique_ptr<IExpr> left;
  const std::unique_ptr<IExpr> right;
  const BinaryOp op;

  explicit BinaryExprNode(SourceLocation loc, BinaryOp op,
                          std::unique_ptr<IExpr> left,
                          std::unique_ptr<IExpr> right)
      : IExpr(kind, loc), left(std::move(left)), right(std::move(right)),
        op(op) {}
};
