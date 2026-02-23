#pragma once

#include "CondNode.hh"
#include <memory>

class Driver;

namespace ast {

struct TargetCondNode : public CondNode {
    std::unique_ptr<CondNode> inner;
    int targetIndex;

    TargetCondNode(std::unique_ptr<CondNode> inner, int targetIndex);
    std::vector<bool> evalMask(Driver& d) const override;
};

} // namespace ast
