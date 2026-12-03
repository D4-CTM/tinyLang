#pragma once

#include "../baseNode.hpp"

class IExpr : public INode {
protected:
  IExpr(NodeKind kind, SourceLocation loc) : INode(kind, loc) {}
};
