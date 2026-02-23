#include "CellCondNode.hh"
#include "driver.hh"
#include "jardinRendering.hh"
#include <cmath>

namespace ast {

static int normalizeQuarter(float deg) {
    int q = static_cast<int>(std::lround(deg / 90.0f)) % 4;
    if (q < 0) q += 4;
    return q;
}

static void quarterToDelta(int q, int& dx, int& dy) {
    dx = 0; dy = 0;
    switch (q) {
        case 0: dx =  0; dy = -1; break; // haut
        case 1: dx = +1; dy =  0; break; // droite
        case 2: dx =  0; dy = +1; break; // bas
        case 3: dx = -1; dy =  0; break; // gauche
    }
}

static int dirToQuarter(int base, RelDir dir) {
    switch (dir) {
        case RelDir::Devant:   return base;
        case RelDir::Derriere: return (base + 2) % 4;
        case RelDir::Gauche:   return (base + 3) % 4;
        case RelDir::Droite:   return (base + 1) % 4;
    }
    return base;
}

static bool inBounds(JardinRendering* J, int x, int y) {
    QSize size = J->tailleJardin();
    return x >= 0 && y >= 0 && x < size.width() && y < size.height();
}

std::vector<bool> CellCondNode::evalMask(Driver& d) const {
    auto* J = d.getJardin();
    const int count = static_cast<int>(J->getTortues().size());
    std::vector<bool> mask(count, false);
    for (int t = 0; t < count; ++t) {
        if (!d.isTortueActive(t)) continue;
        QPoint p = J->position(t);
        int base = normalizeQuarter(J->orientation(t));
        int q = dirToQuarter(base, dir);
        int dx, dy;
        quarterToDelta(q, dx, dy);
        int nx = p.x() + dx;
        int ny = p.y() + dy;
        // Hors grille : condition non définie => false.
        if (!inBounds(J, nx, ny)) continue;
        bool isWall = J->estMur(nx, ny);
        bool ok = false;
        if (test == CellTest::Mur) {
            ok = isWall;
        } else {
            ok = J->estVide(nx, ny);
        }
        mask[t] = ok;
    }
    return mask;
}

} // namespace ast
