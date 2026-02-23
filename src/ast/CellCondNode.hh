#pragma once
#include "CondNode.hh"

namespace ast {

struct CellCondNode : CondNode {
    CellTest test;
    RelDir dir;

    CellCondNode(CellTest t, RelDir d) : test(t), dir(d) {}
    std::vector<bool> evalMask(Driver& d) const override;
};

} // namespace ast
