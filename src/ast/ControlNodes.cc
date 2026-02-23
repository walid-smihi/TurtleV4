#include "ControlNodes.hh"
#include "driver.hh"
#include <cmath>

namespace ast {

void IfNode::exec(Driver& d) const {
    if (!cond) return;
    std::vector<bool> base = d.currentMask();
    std::vector<bool> condMask = cond->evalMask(d);
    // Répartit les tortues actives dans then/else selon la condition.
    std::vector<bool> thenMask(base.size(), false);
    std::vector<bool> elseMask(base.size(), false);
    for (size_t i = 0; i < base.size(); ++i) {
        if (!base[i]) continue;
        if (i < condMask.size() && condMask[i]) thenMask[i] = true;
        else elseMask[i] = true;
    }
    if (thenBlock) {
        d.pushMask(thenMask);
        thenBlock->exec(d);
        d.popMask();
    }
    if (elseBlock) {
        d.pushMask(elseMask);
        elseBlock->exec(d);
        d.popMask();
    }
}

void WhileNode::exec(Driver& d) const {
    if (!cond) return;
    std::vector<bool> active = d.currentMask();
    while (true) {
        std::vector<bool> condMask = cond->evalMask(d);
        std::vector<bool> loopMask(active.size(), false);
        bool any = false;
        for (size_t i = 0; i < active.size(); ++i) {
            if (!active[i]) continue;
            if (i < condMask.size() && condMask[i]) {
                loopMask[i] = true;
                any = true;
            }
        }
        if (!any) break;
        if (body) {
            d.pushMask(loopMask);
            body->exec(d);
            d.popMask();
        }
        // Seules les tortues restées vraies continuent la boucle.
        active = loopMask;
    }
}

void RepeatNode::exec(Driver& d) const {
    int n = 0;
    if (times) {
        n = static_cast<int>(std::lround(times->calculer(d.getContexte())));
    }
    if (n <= 0) return;
    for (int i = 0; i < n; ++i) {
        if (body) body->exec(d);
    }
}

} // namespace ast
