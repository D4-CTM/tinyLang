#pragma once

#include "../expressions/baseExpr.hpp"
#include "baseStmt.hpp"
#include <memory>
#include <string>

class AssignStmt final : public IStmt {
public:
  static constexpr NodeKind kind = NodeKind::Assign;
  const std::string name;
  const std::unique_ptr<IExpr> value;

  explicit AssignStmt(SourceLocation loc, std::string name,
                   std::unique_ptr<IExpr> init)
      : IStmt(kind, loc), name(name), value(std::move(init)) {}
};
