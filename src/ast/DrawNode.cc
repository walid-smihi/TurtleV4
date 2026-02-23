#include "DrawNode.hh"
#include "driver.hh"

namespace ast {

void DrawNode::exec(Driver& d) const {
    d.dessiner();
}

} // namespace ast
