#include "contexte.hh"

double& Contexte::get(const std::string & nom) {
    return variables[nom];
}

const double& Contexte::get(const std::string & nom) const {
    return variables.at(nom);
}

bool Contexte::has(const std::string & nom) const {
    return variables.find(nom) != variables.end();
}

void Contexte::erase(const std::string & nom) {
    variables.erase(nom);
}

double& Contexte::operator[](const std::string & nom) {
    return variables[nom];
}

const double& Contexte::operator[](const std::string & nom) const {
    return variables.at(nom);
}
