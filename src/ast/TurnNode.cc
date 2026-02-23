#include "TurnNode.hh"
#include "driver.hh"
#include <iostream>
#include <cmath>

namespace ast {

void TurnNode::exec(Driver& d) const {
    int n = 1;
    if (times) {
        n = static_cast<int>(std::lround(times->calculer(d.getContexte())));
    }
    std::cout << "[AST] TurnNode::exec dir=" << (dir == TurnDir::Left ? "L" : "R")
              << " times=" << n << "\n";
    switch (dir) {
        case TurnDir::Left:  d.guiTourneGauche(n); break;
        case TurnDir::Right: d.guiTourneDroite(n); break;
    }
}

} // namespace ast
