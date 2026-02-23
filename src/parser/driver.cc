#include "driver.hh"
#include "ProgramNode.hh"
#include "jardinHandler.hh"
#include <iostream>
#include <cmath>

Driver::Driver(JardinHandler * J) {
    monJardin = J;
    program = std::make_unique<ast::ProgramNode>();
}

Driver::~Driver() {
	delete monJardin;
}

const Contexte& Driver::getContexte() const {
    return variables;
}

double Driver::getVariable(const std::string & name) const {
    return variables.get(name);
}

void Driver::setVariable(const std::string & name, double value) {
    variables[name] = value;
}

void Driver::pushArgs(const std::vector<double>& args) {
    // Save previous $n values to restore after function call.
    std::vector<ArgBackup> backup;
    backup.reserve(args.size());
    for (size_t i = 0; i < args.size(); ++i) {
        std::string name = "$" + std::to_string(i + 1);
        bool had = variables.has(name);
        double val = had ? variables.get(name) : 0.0;
        backup.push_back({name, had, val});
        variables[name] = args[i];
    }
    argStack.push_back(std::move(backup));
}

void Driver::popArgs() {
    if (argStack.empty()) return;
    // Restore or clear $n variables after function call.
    std::vector<ArgBackup> backup = std::move(argStack.back());
    argStack.pop_back();
    for (const auto& item : backup) {
        if (item.had) variables[item.name] = item.value;
        else variables.erase(item.name);
    }
}

JardinRendering * Driver::getJardin() {
    return monJardin->getJardin();
}

void Driver::dessiner(){
    monJardin->dessiner();
}

// EXEMPLES
void Driver::changerPositionTortue0(int x, int y) {
    getJardin()->changePosition(0,x,y);
}

float Driver::obtenirOrientationTortue0() {
    return getJardin()->orientation(1);
}

void Driver::nouveauJardin(std::string nomJardin){
    // Reset the GUI state before loading a new garden file.
    // Vide la file de mouvements pour éviter des accès sur des tortues supprimées.
    if (auto* q = getJardin()->getMouvements()) {
        while (!q->empty()) q->pop();
    }
    // Supprime les tortues visibles actuelles (synchro GUI) avant reset.
    int current = getJardin()->nombreTortues();
    for (int i = current; i >= 1; --i) {
        getJardin()->supprimerTortue(i);
    }
    getJardin()->nettoyerJardin();
    getJardin()->construction(nomJardin);
    markJardinLoaded();
}

static int normalizeQuarter(float deg) {
    int q = static_cast<int>(std::lround(deg / 90.0f)) % 4;
    if (q < 0) q += 4;
    return q; // 0,1,2,3
}

static void quarterToDelta(int q, int& dx, int& dy) {
    dx = 0; dy = 0;
    switch (q) {
        case 0: dx =  0; dy = -1; break; // haut
        case 1: dx = +1; dy =  0; break; // droite
        case 2: dx =  0; dy = +1; break; // bas
        case 3: dx = -1; dy =  0; break; // gauche
    }
}

ast::ProgramNode& Driver::getProgram() {
    if (!program) program = std::make_unique<ast::ProgramNode>();
    return *program;
}

void Driver::resetProgram() {
    program = std::make_unique<ast::ProgramNode>();
    explicitMainSeen = false;
    inMainParsing = false;
    activeTortuesLimit = -1;
    pendingTortues = false;
    jardinLoaded = false;
}

bool Driver::isParsingDone() const {
    return parsingDone;
}

void Driver::setParsingDone() {
    parsingDone = true;
}

void Driver::setMainExplicit() {
    explicitMainSeen = true;
}

bool Driver::hasExplicitMain() const {
    return explicitMainSeen;
}

void Driver::setInMainParsing(bool inMain) {
    inMainParsing = inMain;
}

bool Driver::isInMainParsing() const {
    return inMainParsing;
}

std::vector<bool> Driver::currentMask() const {
    auto* J = monJardin ? monJardin->getJardin() : nullptr;
    const int count = J ? static_cast<int>(J->getTortues().size()) : 0;
    std::vector<bool> all(count, true);
    // Apply the global "tortues N" limit to active turtles.
    if (activeTortuesLimit >= 0) {
        for (int i = activeTortuesLimit; i < count; ++i) {
            all[i] = false;
        }
    }
    if (maskStack.empty()) return all;
    std::vector<bool> m = maskStack.back();
    if (static_cast<int>(m.size()) != count) m.resize(count, false);
    return m;
}

void Driver::pushMask(const std::vector<bool>& mask) {
    maskStack.push_back(mask);
}

void Driver::popMask() {
    if (!maskStack.empty()) maskStack.pop_back();
}

bool Driver::isTortueActive(int idx) const {
    std::vector<bool> m = currentMask();
    return idx >= 0 && idx < static_cast<int>(m.size()) && m[idx];
}

void Driver::debugTortues(const std::string& label) const {
    auto* J = monJardin ? monJardin->getJardin() : nullptr;
    if (!J) return;
    const int count = static_cast<int>(J->getTortues().size());
    std::cout << "[DEBUG] " << label << " (" << count << " tortues)\n";
    for (int i = 0; i < count && i < 4; ++i) {
        QPoint p = J->position(i);
        std::cout << "  #" << (i + 1) << " pos=(" << p.x() << "," << p.y()
                  << ") orient=" << J->orientation(i) << "\n";
    }
}

void Driver::debugTortuesAll(const std::string& label) const {
    auto* J = monJardin ? monJardin->getJardin() : nullptr;
    if (!J) return;
    const int count = static_cast<int>(J->getTortues().size());
    std::cout << "[DEBUG] " << label << " (" << count << " tortues)\n";
    for (int i = 0; i < count; ++i) {
        QPoint p = J->position(i);
        std::cout << "  #" << (i + 1) << " pos=(" << p.x() << "," << p.y()
                  << ") orient=" << J->orientation(i) << "\n";
    }
}


void Driver::guiAvance(int n) {
    auto* J = getJardin();
    const int count = static_cast<int>(J->getTortues().size());
    for (int t = 0; t < count; ++t) {
        if (!isTortueActive(t)) continue;
        std::cout << "[DEBUG] Avance tortue #" << (t + 1) << " x" << n << "\n";
        for (int i = 0; i < n; ++i) {
            QPoint p = J->position(t);
            int dx, dy; quarterToDelta(normalizeQuarter(J->orientation(t)), dx, dy);
            int nx = p.x() + dx, ny = p.y() + dy;
            J->changePosition(t, nx, ny);
        }
    }
}

void Driver::guiRecule(int n) {
    auto* J = getJardin();
    const int count = static_cast<int>(J->getTortues().size());
    for (int t = 0; t < count; ++t) {
        if (!isTortueActive(t)) continue;
        std::cout << "[DEBUG] Recule tortue #" << (t + 1) << " x" << n << "\n";
        for (int i = 0; i < n; ++i) {
            QPoint p = J->position(t);
            int dx, dy; quarterToDelta(normalizeQuarter(J->orientation(t)), dx, dy);
            int nx = p.x() - dx, ny = p.y() - dy;
            J->changePosition(t, nx, ny);
        }
    }
}

void Driver::guiSaute(int n) {
    auto* J = getJardin();
    const int count = static_cast<int>(J->getTortues().size());
    for (int t = 0; t < count; ++t) {
        if (!isTortueActive(t)) continue;
        std::cout << "[DEBUG] Saute tortue #" << (t + 1) << " x" << n << "\n";
        for (int i = 0; i < n; ++i) {
            QPoint p = J->position(t);
            int dx, dy; quarterToDelta(normalizeQuarter(J->orientation(t)), dx, dy);
            int nx = p.x() + 2*dx, ny = p.y() + 2*dy;
            J->changePosition(t, nx, ny);
        }
    }
}

void Driver::guiTourneGauche(int n) {
    auto* J = getJardin();
    const int count = static_cast<int>(J->getTortues().size());
    for (int t = 0; t < count; ++t) {
        if (!isTortueActive(t)) continue;
        std::cout << "[DEBUG] TourneGauche tortue #" << (t + 1) << " x" << n << "\n";
        for (int i = 0; i < n; ++i) {
            float o = J->orientation(t);
            J->changeOrientation(t, o - 90.0f);
        }
    }
}

void Driver::guiTourneDroite(int n) {
    auto* J = getJardin();
    const int count = static_cast<int>(J->getTortues().size());
    for (int t = 0; t < count; ++t) {
        if (!isTortueActive(t)) continue;
        std::cout << "[DEBUG] TourneDroite tortue #" << (t + 1) << " x" << n << "\n";
        for (int i = 0; i < n; ++i) {
            float o = J->orientation(t);
            J->changeOrientation(t, o + 90.0f);
        }
    }
}

void Driver::guiCouleur(int r, int g, int b) {
    auto* J = getJardin();
    const int count = static_cast<int>(J->getTortues().size());
    for (int t = 0; t < count; ++t) {
        if (!isTortueActive(t)) continue;
        std::cout << "[DEBUG] Couleur tortue #" << (t + 1) << " rgb("
                  << r << "," << g << "," << b << ")\n";
        J->changeCouleur(t, r, g, b);
    }
}

void Driver::setTortues(int n) {
    if (n < 0) return;
    activeTortuesLimit = n;
    auto* J = getJardin();
    int count = J->nombreTortues();
    if (n < count) {
        // Remove extra turtles to reach exactly N.
        for (int i = count; i > n; --i) {
            J->supprimerTortue(i);
        }
        return;
    }
    for (int i = count; i < n; ++i) {
        // Create missing turtles at default position (0,0).
        J->nouvelleTortue();
    }
}

void Driver::requestTortues(int n) {
    if (n < 0) return;
    activeTortuesLimit = n;
    pendingTortues = true;
    if (jardinLoaded) {
        setTortues(n);
        pendingTortues = false;
    }
}

void Driver::applyPendingTortues() {
    if (pendingTortues) {
        setTortues(activeTortuesLimit);
        pendingTortues = false;
    }
}

void Driver::markJardinLoaded() {
    jardinLoaded = true;
    if (pendingTortues) {
        setTortues(activeTortuesLimit);
        pendingTortues = false;
    }
}

bool Driver::isJardinLoaded() const {
    return jardinLoaded;
}
