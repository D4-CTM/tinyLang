#pragma once

#include "baseNode.hpp"
#include <memory>
#include <vector>

// TODO: change to stmt list
using ItemsVector = std::vector<std::unique_ptr<INode>>;

class ProgramNode final : public INode {
public:
    static constexpr NodeKind kind = NodeKind::Program;
    const ItemsVector items;

    ProgramNode(SourceLocation loc, ItemsVector items) 
        : INode(kind, loc), items(std::move(items)) {}
};
