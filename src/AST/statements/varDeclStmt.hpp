#pragma once

#include "baseStmt.hpp"
#include <optional>
#include <string>

class VarDeclStmt final : public IStmt {
public:
  static constexpr NodeKind kind = NodeKind::VarDecl;
  const DataType type;
  const std::string name;
  const std::optional<ExprPtr> init;

  explicit VarDeclStmt(SourceLocation loc, std::string name, DataType type,
                       ExprPtr init)
      : IStmt(kind, loc), type(type), name(name), init(std::move(init)) {}

  explicit VarDeclStmt(SourceLocation loc, std::string name, DataType type)
      : IStmt(kind, loc), type(type), name(name) {}
};
