#pragma once
#include "StmtNode.hh"
#include "CondNode.hh"
#include "BlockNode.hh"
#include "expression.hh"
#include <memory>
#include <utility>
#include <vector>

namespace ast {

struct IfNode : StmtNode {
    std::unique_ptr<CondNode> cond;
    std::unique_ptr<BlockNode> thenBlock;
    std::unique_ptr<BlockNode> elseBlock;

    IfNode(std::unique_ptr<CondNode> c,
           std::unique_ptr<BlockNode> t,
           std::unique_ptr<BlockNode> e)
        : cond(std::move(c)), thenBlock(std::move(t)), elseBlock(std::move(e)) {}

    void exec(Driver& d) const override;
};

struct WhileNode : StmtNode {
    std::unique_ptr<CondNode> cond;
    std::unique_ptr<BlockNode> body;

    WhileNode(std::unique_ptr<CondNode> c, std::unique_ptr<BlockNode> b)
        : cond(std::move(c)), body(std::move(b)) {}

    void exec(Driver& d) const override;
};

struct RepeatNode : StmtNode {
    ExpressionPtr times;
    std::unique_ptr<BlockNode> body;

    RepeatNode(ExpressionPtr t, std::unique_ptr<BlockNode> b)
        : times(std::move(t)), body(std::move(b)) {}

    void exec(Driver& d) const override;
};

} // namespace ast
