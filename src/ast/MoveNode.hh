#pragma once
#include "StmtNode.hh"
#include "expression.hh"
#include <utility>

class Driver;

namespace ast {

enum class MoveKind { Avance, Recule, Saute };

struct MoveNode : StmtNode {
    MoveKind kind;
    ExpressionPtr times;

    MoveNode(MoveKind k, ExpressionPtr t) : kind(k), times(std::move(t)) {}
    void exec(Driver& d) const override;
};

} // namespace ast
