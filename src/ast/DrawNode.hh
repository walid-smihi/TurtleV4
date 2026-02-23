#pragma once

#include "StmtNode.hh"

class Driver;

namespace ast {

struct DrawNode : public StmtNode {
    void exec(Driver& d) const override;
};

} // namespace ast
