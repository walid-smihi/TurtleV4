#include "TargetCondNode.hh"
#include "driver.hh"

namespace ast {

TargetCondNode::TargetCondNode(std::unique_ptr<CondNode> inner, int targetIndex)
    : inner(std::move(inner)), targetIndex(targetIndex) {}

std::vector<bool> TargetCondNode::evalMask(Driver& d) const {
    if (!inner) return {};
    std::vector<bool> mask = inner->evalMask(d);
    // Conserve uniquement le résultat de condition pour la tortue ciblée.
    std::vector<bool> out(mask.size(), false);
    if (targetIndex >= 0 && targetIndex < static_cast<int>(mask.size())) {
        out[targetIndex] = mask[targetIndex];
    }
    return out;
}

} // namespace ast
