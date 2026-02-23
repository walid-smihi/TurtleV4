#include "CallNode.hh"
#include "ProgramNode.hh"
#include "driver.hh"
#include <cmath>
#include <iostream>

namespace ast {

CallNode::CallNode(std::string name, std::vector<ExpressionPtr> args)
    : name(std::move(name)), args(std::move(args)) {}

void CallNode::exec(Driver& d) const {
    const BlockNode* fn = d.getProgram().getFunction(name);
    if (!fn) {
        std::cerr << "Fonction inconnue: " << name << "\n";
        return;
    }
    std::vector<double> values;
    values.reserve(args.size());
    for (const auto& expr : args) {
        double v = expr ? expr->calculer(d.getContexte()) : 0.0;
        values.push_back(v);
    }
    // Lie $1..$n pour cet appel, exécute, puis restaure l'ancien contexte.
    d.pushArgs(values);
    fn->exec(d);
    d.popArgs();
}

} // namespace ast
