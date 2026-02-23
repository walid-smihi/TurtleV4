#pragma once
#include "StmtNode.hh"
#include "expression.hh"
#include <utility>

class Driver;

namespace ast {

enum class TurnDir { Left, Right };

struct TurnNode : StmtNode {
    TurnDir dir;
    ExpressionPtr times;

    TurnNode(TurnDir d, ExpressionPtr t) : dir(d), times(std::move(t)) {}
    void exec(Driver& d) const override;
};

} // namespace ast
