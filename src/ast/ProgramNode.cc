#include "ProgramNode.hh"

namespace ast {

ProgramNode::ProgramNode()
    : mainBlock(std::make_unique<BlockNode>()) {}

void ProgramNode::exec(Driver& d) const {
    std::cout << "[AST] ProgramNode::exec\n";
    if (mainBlock) mainBlock->exec(d);
}

bool ProgramNode::addFunction(const std::string& name, std::unique_ptr<BlockNode> block) {
    if (!block) return false;
    if (functions.find(name) != functions.end()) return false;
    functions.emplace(name, std::move(block));
    return true;
}

const BlockNode* ProgramNode::getFunction(const std::string& name) const {
    auto it = functions.find(name);
    if (it == functions.end()) return nullptr;
    return it->second.get();
}

} // namespace ast
