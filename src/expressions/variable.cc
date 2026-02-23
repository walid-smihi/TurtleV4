#include "variable.hh"
#include <stdexcept>

Variable::Variable(const std::string& nom) : _nom(nom) {}

double Variable::calculer(const Contexte & contexte) const {
    if (!contexte.has(_nom)) {
        throw std::runtime_error("Variable inconnue: " + _nom);
    }
    return contexte.get(_nom);
}
