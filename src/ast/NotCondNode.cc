#include "NotCondNode.hh"
#include "driver.hh"

namespace ast {

std::vector<bool> NotCondNode::evalMask(Driver& d) const {
    if (!inner) return {};
    std::vector<bool> mask = inner->evalMask(d);
    for (size_t i = 0; i < mask.size(); ++i) {
        if (!d.isTortueActive(static_cast<int>(i))) {
            mask[i] = false;
        } else {
            mask[i] = !mask[i];
        }
    }
    return mask;
}

} // namespace ast
