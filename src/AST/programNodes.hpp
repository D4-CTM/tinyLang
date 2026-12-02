#pragma once

#include "baseNode.hpp"
#include <memory>
#include <vector>

// TODO: change to stmt list
using ItemsVector = std::vector<std::unique_ptr<BaseNode>>;

class ProgramNode final : public BaseNode {
public:
    static constexpr NodeKind kind = NodeKind::Program;
    const ItemsVector items;

    ProgramNode(SourceLocation loc, ItemsVector items) 
        : BaseNode(kind, loc), items(std::move(items)) {}
};
