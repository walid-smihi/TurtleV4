#pragma once

#include "StmtNode.hh"
#include <memory>

class Driver;

namespace ast {

struct TargetNode : public StmtNode {
    std::unique_ptr<StmtNode> inner;
    int targetIndex;

    TargetNode(std::unique_ptr<StmtNode> inner, int targetIndex);
    void exec(Driver& d) const override;
};

} // namespace ast
