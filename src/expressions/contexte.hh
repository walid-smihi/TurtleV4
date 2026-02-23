#ifndef context_h
#define context_h

#include <string>
#include <map>

class Contexte {
private:
    std::map<std::string, double> variables;

public:
    Contexte() = default;
    Contexte(const Contexte & autre) = default;

    double& get(const std::string & nom);
    const double& get(const std::string & nom) const;
    bool has(const std::string & nom) const;
    void erase(const std::string & nom);

    double& operator[](const std::string & nom);
    const double& operator[](const std::string & nom) const;

};


#endif
