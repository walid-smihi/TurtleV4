#include "BlockNode.hh"

namespace ast {

void BlockNode::add(std::unique_ptr<StmtNode> s) {
    stmts.push_back(std::move(s));
}

void BlockNode::exec(Driver& d) const {
    for (auto const& s : stmts) s->exec(d);
}

} // namespace ast
