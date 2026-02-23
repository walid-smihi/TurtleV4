#pragma once

#include "StmtNode.hh"
#include "expression.hh"
#include <memory>
#include <string>
#include <vector>

class Driver;

namespace ast {

struct CallNode : public StmtNode {
    std::string name;
    std::vector<ExpressionPtr> args;

    CallNode(std::string name, std::vector<ExpressionPtr> args);
    void exec(Driver& d) const override;
};

} // namespace ast
