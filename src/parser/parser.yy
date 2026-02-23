%skeleton "lalr1.cc"
%require "3.0"

%defines
%define api.parser.class { Parser }
%define api.value.type variant
%define parse.assert

%locations

%code requires{
    #include "contexte.hh"
    #include "expressionBinaire.hh"
    #include "expressionUnaire.hh"
    #include "constante.hh"
    #include "variable.hh"
    #include "CondNode.hh"
    #include "BlockNode.hh"
    #include "StmtNode.hh"
    #include <memory>
    #include <vector>

    
    class Scanner;
    class Driver;
}

%parse-param { Scanner &scanner }
%parse-param { Driver &driver }

%code{
    #include <iostream>
    #include <string>
    #include <memory>
    #include <thread>
    #include <chrono>
    #include <cmath>
    #include "scanner.hh"
    #include "driver.hh"

    // AST (grâce à INCLUDEPATH += $$PWD/ast dans tortue.pro)
    #include "ProgramNode.hh"
    #include "BlockNode.hh"
    #include "MoveNode.hh"
    #include "TurnNode.hh"
    #include "ColorNode.hh"
    #include "TargetNode.hh"
    #include "TargetCondNode.hh"
    #include "CallNode.hh"
    #include "DrawNode.hh"
    #include "ControlNodes.hh"
    #include "CellCondNode.hh"
    #include "NotCondNode.hh"

    #undef  yylex
    #define yylex scanner.yylex
}

%token                  NL
%token                  END
%token                  END_OF_FILE
%token                  DIRECTION
%token                  JARDIN
%token <std::string>    CHAINE
%token <std::string>    STRING
%token <int>            NUMBER
%token <int>            ARG
%token <std::string>    HEXCOLOR
%token                  FONCTION
%token                  MAIN
%token                  AVANCE
%token                  RECULE
%token                  SAUTE
%token                  FOIS
%token                  COULEUR
%token                  TORTUES
%token                  CARAPACE
%token                  MOTIF
%token                  DESSINER
%token                  TOURNE
%token                  GAUCHE
%token                  DROITE
%token                  A
%token                  SI
%token                  SINON
%token                  TANT
%token                  QUE
%token                  REPETE
%token                  MUR
%token                  VIDE
%token                  DEVANT
%token                  DERRIERE
%token                  PAS
%token                  DE
%type <ExpressionPtr>   expr term factor opt_repeat repeat_expr
%type <std::unique_ptr<ast::StmtNode>> instruction targetable_instruction control_instruction preproc_instruction block_ligne
%type <std::unique_ptr<ast::BlockNode>> block block_lignes opt_sinon
%type <std::unique_ptr<ast::CondNode>> cond base_cond
%type <ast::RelDir> direction
%type <std::vector<ExpressionPtr>> args opt_args
%type <int> skip_nl
%type <int> opt_target
%type <int> opt_cond_target

%precedence ARGSEP
%left '+' '-'
%left '*' '/'
%right UMINUS
%%

programme:

    elements skip_nl END_OF_FILE {
        if (driver.isParsingDone()) {
            // Prevent re-parsing loop triggered by Jardin::updateJardin().
            for (;;) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
        }

        std::cout << "Fin de fichier rencontrée" << std::endl;

        driver.applyPendingTortues();
        driver.debugTortuesAll("Avant execution");
        // Exécute la structure intermédiaire
        driver.getProgram().exec(driver);

        // Déclenche l’animation GUI
        driver.dessiner();
        driver.debugTortuesAll("Apres execution");
        driver.setParsingDone();

        YYACCEPT;
    }
;

elements:
    /* vide */
  | elements element
;

element:
    skip_nl NUMBER NUMBER NL {
        std::cout << "Déplace la tortue 0 en : (" << $2 << ";" << $3 << ")" << std::endl;
        driver.changerPositionTortue0($2,$3);
    }
  | skip_nl DIRECTION NL {
        std::cout << "La tortue est orientée à " << driver.obtenirOrientationTortue0() << "°" << std::endl;
    }
  | skip_nl instruction NL {
        if (driver.hasExplicitMain()) {
            std::cerr << "Instruction au niveau global alors qu'un main existe\n";
        } else if ($2) {
            driver.getProgram().mainBlock->add(std::move($2));
        }
    }
  | skip_nl main_shell
  | skip_nl FONCTION CHAINE ':' NL block END FONCTION {
        if (!driver.getProgram().addFunction($3, std::move($6))) {
            std::cerr << "Fonction deja definie: " << $3 << std::endl;
        }
    }
;

    main_shell:
        FONCTION MAIN ':' NL {
            driver.resetProgram(); // recrée un ProgramNode propre
            driver.setMainExplicit();
            driver.setInMainParsing(true);
        }
        main_lignes
        END FONCTION {
            std::cout << "Bloc main reconnu" << std::endl;
            driver.setInMainParsing(false);
        }
    ;



main_lignes:
    /* vide */
  | main_lignes main_ligne
;

main_ligne:
    NL
  | instruction NL {
        if ($1) driver.getProgram().mainBlock->add(std::move($1));
    }
;

instruction:
    targetable_instruction opt_target {
        // Enveloppe l'instruction ciblable avec @n via un masque temporaire.
        if ($2 == 0) {
            std::cerr << "Erreur: @0 n'est pas valide (indexation 1-based)\n";
            $$ = nullptr;
        } else if ($1 && $2 > 0) {
            $$ = std::make_unique<ast::TargetNode>(std::move($1), $2 - 1);
        } else {
            $$ = std::move($1);
        }
    }
  | control_instruction { $$ = std::move($1); }
  | preproc_instruction { $$ = std::move($1); }
;

targetable_instruction:
    AVANCE opt_repeat {
        $$ = std::make_unique<ast::MoveNode>(ast::MoveKind::Avance, $2);
    }
  | RECULE opt_repeat {
        $$ = std::make_unique<ast::MoveNode>(ast::MoveKind::Recule, $2);
    }
  | SAUTE opt_repeat {
        $$ = std::make_unique<ast::MoveNode>(ast::MoveKind::Saute, $2);
    }
  | TOURNE opt_a GAUCHE opt_repeat {
        $$ = std::make_unique<ast::TurnNode>(ast::TurnDir::Left, $4);
    }
  | TOURNE opt_a DROITE opt_repeat {
        $$ = std::make_unique<ast::TurnNode>(ast::TurnDir::Right, $4);
    }
  | COULEUR HEXCOLOR {
        if (driver.hasExplicitMain() && !driver.isInMainParsing()) {
            std::cerr << "couleur uniquement dans le main\n";
            $$ = nullptr;
        } else {
            int r = std::stoi($2.substr(1,2), nullptr, 16);
            int g = std::stoi($2.substr(3,2), nullptr, 16);
            int b = std::stoi($2.substr(5,2), nullptr, 16);
            $$ = std::make_unique<ast::ColorNode>(r, g, b);
        }
    }
  | COULEUR CARAPACE HEXCOLOR {
        if (driver.hasExplicitMain() && !driver.isInMainParsing()) {
            std::cerr << "couleur uniquement dans le main\n";
            $$ = nullptr;
        } else {
            int r = std::stoi($3.substr(1,2), nullptr, 16);
            int g = std::stoi($3.substr(3,2), nullptr, 16);
            int b = std::stoi($3.substr(5,2), nullptr, 16);
            $$ = std::make_unique<ast::ColorNode>(r, g, b);
        }
    }
  | COULEUR MOTIF HEXCOLOR {
        if (driver.hasExplicitMain() && !driver.isInMainParsing()) {
            std::cerr << "couleur uniquement dans le main\n";
            $$ = nullptr;
        } else {
            int r = std::stoi($3.substr(1,2), nullptr, 16);
            int g = std::stoi($3.substr(3,2), nullptr, 16);
            int b = std::stoi($3.substr(5,2), nullptr, 16);
            $$ = std::make_unique<ast::ColorNode>(r, g, b);
        }
    }
  | CHAINE opt_args {
        $$ = std::make_unique<ast::CallNode>($1, std::move($2));
    }
;

control_instruction:
    SI cond ':' NL block opt_sinon END SI {
        $$ = std::make_unique<ast::IfNode>(std::move($2), std::move($5), std::move($6));
    }
  | TANT QUE cond ':' NL block END TANT QUE {
        $$ = std::make_unique<ast::WhileNode>(std::move($3), std::move($6));
    }
  | REPETE repeat_expr ':' NL block END REPETE {
        $$ = std::make_unique<ast::RepeatNode>($2, std::move($5));
    }
  | DESSINER {
        if (driver.hasExplicitMain() && !driver.isInMainParsing()) {
            std::cerr << "dessiner uniquement dans le main\n";
            $$ = nullptr;
        } else {
            $$ = std::make_unique<ast::DrawNode>();
        }
    }
;

preproc_instruction:
    TORTUES expr {
        // Directive préprocesseur : appliquée immédiatement (pas dans l'AST).
        if (driver.hasExplicitMain() && !driver.isInMainParsing()) {
            std::cerr << "tortues uniquement dans le main\n";
            $$ = nullptr;
        } else {
            int n = static_cast<int>(std::lround($2->calculer(driver.getContexte())));
            driver.requestTortues(n);
            $$ = nullptr;
        }
    }
  | JARDIN STRING {
        // Directive préprocesseur : charge/remplace le jardin immédiatement.
        if (driver.hasExplicitMain() && !driver.isInMainParsing()) {
            std::cerr << "jardin uniquement dans le main\n";
            $$ = nullptr;
        } else {
            driver.nouveauJardin($2);
            $$ = nullptr;
        }
    }
;


opt_a:
    /* vide */
  | A
;

opt_fois:
    /* vide */
  | FOIS
;

skip_nl:
    /* vide */ { $$ = 0; }
  | skip_nl NL { $$ = 0; }
;

opt_target:
    /* vide */ { $$ = -1; }
  | '@' NUMBER { $$ = $2; }
;

opt_cond_target:
    /* vide */ { $$ = -1; }
  | '@' NUMBER { $$ = $2; }
;


block:
    block_lignes { $$ = std::move($1); }
;

block_lignes:
    /* vide */ { $$ = std::make_unique<ast::BlockNode>(); }
  | block_lignes block_ligne {
        $$ = std::move($1);
        if ($2) $$->add(std::move($2));
    }
;

block_ligne:
    NL { $$ = std::unique_ptr<ast::StmtNode>(); }
  | instruction NL { $$ = std::move($1); }
;

opt_sinon:
    /* vide */ { $$ = std::unique_ptr<ast::BlockNode>(); }
  | SINON ':' NL block { $$ = std::move($4); }
;

cond:
    base_cond opt_cond_target {
        // Autorise @n sur les conditions via un filtrage du masque.
        if ($2 == 0) {
            std::cerr << "Erreur: @0 n'est pas valide (indexation 1-based)\n";
            $$ = nullptr;
        } else if ($2 > 0) {
            $$ = std::make_unique<ast::TargetCondNode>(std::move($1), $2 - 1);
        } else {
            $$ = std::move($1);
        }
    }
;

base_cond:
    MUR direction {
        $$ = std::make_unique<ast::CellCondNode>(ast::CellTest::Mur, $2);
    }
  | VIDE direction {
        $$ = std::make_unique<ast::CellCondNode>(ast::CellTest::Vide, $2);
    }
  | PAS DE MUR direction {
        $$ = std::make_unique<ast::NotCondNode>(
            std::make_unique<ast::CellCondNode>(ast::CellTest::Mur, $4)
        );
    }
  | PAS DE VIDE direction {
        $$ = std::make_unique<ast::NotCondNode>(
            std::make_unique<ast::CellCondNode>(ast::CellTest::Vide, $4)
        );
    }
;

direction:
    DEVANT    { $$ = ast::RelDir::Devant; }
  | DERRIERE  { $$ = ast::RelDir::Derriere; }
  | opt_a GAUCHE { $$ = ast::RelDir::Gauche; }
  | opt_a DROITE { $$ = ast::RelDir::Droite; }
;

opt_repeat:
    /* vide */ { $$ = std::make_shared<Constante>(1); }
  | repeat_expr { $$ = $1; }
;

repeat_expr:
    // "N fois" ou juste "N" (pas d'expression vide => refuse "avance fois").
    expr opt_fois { $$ = $1; }
;

opt_args:
    /* vide */ { $$ = std::vector<ExpressionPtr>(); }
  | args       { $$ = std::move($1); }
;

args:
    expr %prec ARGSEP { $$ = std::vector<ExpressionPtr>{ $1 }; }
  | args expr %prec ARGSEP { $$ = std::move($1); $$.push_back($2); }
;

expr:
    expr '+' term { $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::plus); }
  | expr '-' term { $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::moins); }
  | term          { $$ = $1; }
;

term:
    term '*' factor { $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::multiplie); }
  | term '/' factor { $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::divise); }
  | factor          { $$ = $1; }
;

factor:
    NUMBER                 { $$ = std::make_shared<Constante>($1); }
  | ARG                    { $$ = std::make_shared<Variable>("$" + std::to_string($1)); }
  | CHAINE                 { $$ = std::make_shared<Variable>($1); }
  | '-' factor %prec UMINUS { $$ = std::make_shared<ExpressionUnaire>($2, OperateurUnaire::neg); }
  | '(' expr ')'           { $$ = $2; }
;

%%

void yy::Parser::error( const location_type &l, const std::string & err_msg) {
    std::cerr << "Erreur : " << l << ", " << err_msg << std::endl;
}
