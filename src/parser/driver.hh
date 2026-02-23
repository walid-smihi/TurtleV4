#ifndef DRIVER_H
#define DRIVER_H

#include <map>
#include <memory>
#include <string>
#include <QPoint>
#include <QColor>
#include <QSize>
#include <vector>
#include "contexte.hh"

class JardinHandler;
class JardinRendering;

namespace ast { struct ProgramNode;}

class Driver {
private:      
    JardinHandler * monJardin;
    Contexte variables;
    std::unique_ptr<ast::ProgramNode> program;
    bool parsingDone = false;
    bool explicitMainSeen = false;
    bool inMainParsing = false;
    int activeTortuesLimit = -1;
    bool pendingTortues = false;
    bool jardinLoaded = false;
    std::vector<std::vector<bool>> maskStack;
    struct ArgBackup {
        std::string name;
        bool had = false;
        double value = 0.0;
    };
    std::vector<std::vector<ArgBackup>> argStack;

public:
    ast::ProgramNode& getProgram();  // lazy create
    Driver(JardinHandler * J);
    ~Driver();
    const   Contexte& getContexte() const;
    double  getVariable(const std::string& name) const;
    void    setVariable(const std::string& name, double value);
    void    pushArgs(const std::vector<double>& args);
    void    popArgs();
    JardinRendering* getJardin();
    void    dessiner();
/* EXEMPLE */
    void    changerPositionTortue0(int x, int y);
    float   obtenirOrientationTortue0();
    void    nouveauJardin(std::string nomJardin);

    void resetProgram();
    void setMainExplicit();
    bool hasExplicitMain() const;
    void setInMainParsing(bool inMain);
    bool isInMainParsing() const;
    bool isParsingDone() const;
    void setParsingDone();
    std::vector<bool> currentMask() const;
    void pushMask(const std::vector<bool>& mask);
    void popMask();
    bool isTortueActive(int idx) const;
    void debugTortues(const std::string& label) const;
    void debugTortuesAll(const std::string& label) const;
    // Exécution des mouvements (utilisée par l’AST)
    void guiAvance(int n);
    void guiRecule(int n);
    void guiSaute(int n);
    void guiTourneGauche(int n);
    void guiTourneDroite(int n);
    void guiCouleur(int r, int g, int b);
    void setTortues(int n);
    void requestTortues(int n);
    void applyPendingTortues();
    void markJardinLoaded();
    bool isJardinLoaded() const;

};

#endif
