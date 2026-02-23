#pragma once

#include <vector>

class Driver;

namespace ast {

enum class CellTest { Mur, Vide };
enum class RelDir { Devant, Derriere, Gauche, Droite };

struct CondNode {
    virtual ~CondNode() = default;
    virtual std::vector<bool> evalMask(Driver& d) const = 0;
};

} // namespace ast
