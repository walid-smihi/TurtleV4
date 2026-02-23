#include "MoveNode.hh"
#include "driver.hh" // adapte si ton include path permet "driver.hh"
#include <iostream>
#include <cmath>

namespace ast {

void MoveNode::exec(Driver& d) const {
    int n = 1;
    if (times) {
        n = static_cast<int>(std::lround(times->calculer(d.getContexte())));
    }
    if (n == 0) return;
    // Un nombre négatif inverse le sens; "saute" négatif devient recule de 2 cases.
    MoveKind useKind = kind;
    int useTimes = n;
    if (n < 0) {
        useTimes = -n;
        switch (kind) {
            case MoveKind::Avance: useKind = MoveKind::Recule; break;
            case MoveKind::Recule: useKind = MoveKind::Avance; break;
            case MoveKind::Saute:
                useKind = MoveKind::Recule;
                useTimes = -n * 2;
                break;
        }
    }
    switch (useKind) {
        case MoveKind::Avance: d.guiAvance(useTimes); break;
        case MoveKind::Recule: d.guiRecule(useTimes); break;
        case MoveKind::Saute:  d.guiSaute(useTimes);  break;
    }
}

} // namespace ast
