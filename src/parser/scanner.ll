%{

#include "scanner.hh"
#include <cstdlib>

#define YY_NO_UNISTD_H

using token = yy::Parser::token;

#undef  YY_DECL
#define YY_DECL int Scanner::yylex( yy::Parser::semantic_type * const lval, yy::Parser::location_type *loc )
#define yylval lval

/* update location on matching */
#define YY_USER_ACTION loc->step(); loc->columns(yyleng);

%}

%option c++
%option yyclass="Scanner"
%option noyywrap

%%

[ \t\r]+            { /* ignore */ }

"--".*              { /* ignore */ }

"fonction"          { return token::FONCTION; }
"main"              { return token::MAIN; }
"fin"               { return token::END; }
"tourne"            { return token::TOURNE; }
"si"                { return token::SI; }
"sinon"             { return token::SINON; }
"tant"              { return token::TANT; }
"que"               { return token::QUE; }
"repete"            { return token::REPETE; }
"mur"               { return token::MUR; }
"vide"              { return token::VIDE; }
"devant"            { return token::DEVANT; }
"derriere"          { return token::DERRIERE; }
"pas"               { return token::PAS; }
"de"                { return token::DE; }
"gauche"            { return token::GAUCHE; }
"droite"            { return token::DROITE; }
"a"                 { return token::A; }
"à"                 { return token::A; }

":"                 { return ':'; }
"+"                 { return '+'; }
"-"                 { return '-'; }
"*"                 { return '*'; }
"/"                 { return '/'; }
"("                 { return '('; }
")"                 { return ')'; }

"direction"         { return token::DIRECTION; }
"jardin"            { return token::JARDIN; }
"couleur"           { return token::COULEUR; }
"tortues"           { return token::TORTUES; }
"carapace"          { return token::CARAPACE; }
"motif"             { return token::MOTIF; }
"dessiner"          { return token::DESSINER; }

"#"[0-9a-fA-F]{6}    {
                        yylval->build<std::string>(YYText());
                        return token::HEXCOLOR;
                    }

"'"[^'\n]*"'"       {
                        std::string s(YYText());
                        yylval->build<std::string>(s.substr(1, s.size() - 2));
                        return token::STRING;
                    }

"$"[0-9]+           {
                        yylval->build<int>(std::atoi(YYText() + 1));
                        return token::ARG;
                    }

[0-9]+              {
                        yylval->build<int>(std::atoi(YYText()));
                        return token::NUMBER;
                    }

"avance"    { return token::AVANCE; }
"recule"    { return token::RECULE; }
"saute"     { return token::SAUTE; }
"fois"      { return token::FOIS; }

"@"                 { return '@'; }

[a-zA-Z0-9]+        {
                        yylval->build<std::string>(YYText());
                        return token::CHAINE;
                    }

"\n"                {
                        loc->lines();
                        return token::NL;
                    }

<<EOF>>             {
                        return token::END_OF_FILE;
                    }

%%
