#pragma once
#include "CondNode.hh"
#include <memory>

namespace ast {

struct NotCondNode : CondNode {
    std::unique_ptr<CondNode> inner;

    explicit NotCondNode(std::unique_ptr<CondNode> c) : inner(std::move(c)) {}
    std::vector<bool> evalMask(Driver& d) const override;
};

} // namespace ast
