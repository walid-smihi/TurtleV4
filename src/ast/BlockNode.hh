#pragma once
#include "StmtNode.hh"
#include <memory>
#include <utility>
#include <vector>

namespace ast {

struct BlockNode : StmtNode {
    std::vector<std::unique_ptr<StmtNode>> stmts;

    void add(std::unique_ptr<StmtNode> s);
    void exec(Driver& d) const override;
};

} // namespace ast
