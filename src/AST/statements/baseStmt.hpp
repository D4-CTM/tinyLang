#pragma once

#include "../expressions/baseExpr.hpp"
#include "../baseNode.hpp"
#include <memory>

using ExprPtr = std::unique_ptr<IExpr>;

class IStmt : public INode {
protected:
  IStmt(NodeKind kind, SourceLocation loc) : INode(kind, loc) {}
};

