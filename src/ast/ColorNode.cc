#include "ColorNode.hh"
#include "driver.hh"

namespace ast {

ColorNode::ColorNode(int r, int g, int b) : r(r), g(g), b(b) {}

void ColorNode::exec(Driver& d) const {
    d.guiCouleur(r, g, b);
}

} // namespace ast
