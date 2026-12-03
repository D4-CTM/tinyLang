#pragma once

#include "baseExpr.hpp"
#include <string>

class IdentExpr final : public IExpr {
public:
  static constexpr NodeKind kind = NodeKind::IdentExpr;
  const std::string name;

  explicit IdentExpr(SourceLocation loc, std::string name)
      : IExpr(kind, loc), name(name) {}
};
