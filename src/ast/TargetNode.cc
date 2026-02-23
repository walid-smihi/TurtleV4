#include "TargetNode.hh"
#include "driver.hh"
#include <vector>

namespace ast {

TargetNode::TargetNode(std::unique_ptr<StmtNode> inner, int targetIndex)
    : inner(std::move(inner)), targetIndex(targetIndex) {}

void TargetNode::exec(Driver& d) const {
    if (!inner) return;
    std::vector<bool> mask = d.currentMask();
    // Exécute l'instruction interne avec un masque temporaire ciblant @n,
    // mais uniquement si la tortue est active dans le masque courant.
    std::vector<bool> single(mask.size(), false);
    if (targetIndex >= 0 && targetIndex < static_cast<int>(mask.size())
        && mask[targetIndex]) {
        single[targetIndex] = true;
    }
    d.pushMask(single);
    inner->exec(d);
    d.popMask();
}

} // namespace ast
