#pragma once

#include "baseExprNode.hpp"
#include <memory>
#include <vector>

class CallExprNode final : public IExpr {
public:
  static constexpr NodeKind kind = NodeKind::CallExpr;
  const std::vector<std::unique_ptr<IExpr>> exprs;
  const std::string name;

  explicit CallExprNode(SourceLocation loc, std::string name,
                        std::vector<std::unique_ptr<IExpr>> exprs)
      : IExpr(kind, loc), exprs(std::move(exprs)), name(name) {}
};
