#pragma once
#include "BlockNode.hh"
#include <memory>
#include <string>
#include <unordered_map>
#include <iostream>

class Driver;

namespace ast {

struct ProgramNode {
    std::unique_ptr<BlockNode> mainBlock;
    std::unordered_map<std::string, std::unique_ptr<BlockNode>> functions;

    ProgramNode();
    void exec(Driver& d) const;
    bool addFunction(const std::string& name, std::unique_ptr<BlockNode> block);
    const BlockNode* getFunction(const std::string& name) const;
};

} // namespace ast
