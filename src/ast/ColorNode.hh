#pragma once

#include "StmtNode.hh"

class Driver;

namespace ast {

struct ColorNode : public StmtNode {
    int r;
    int g;
    int b;
    ColorNode(int r, int g, int b);
    void exec(Driver& d) const override;
};

} // namespace ast
