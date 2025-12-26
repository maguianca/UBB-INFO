
%option noyywrap

%{
#include "parser.tab.h"
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <algorithm>

using namespace std;

int line = 1;
int yylex(void);
class Atom {
public:
    string value;
    int cod;
    Atom(const string& val, const int &cod) : value(val), cod(cod) {}
};

struct TreeNode {
    string identifier;
    int position;
    unique_ptr<TreeNode> left;
    unique_ptr<TreeNode> right;
    TreeNode(const string& id, int pos) : identifier(id), position(pos), left(nullptr), right(nullptr) {}
};

class TS {
private:
    unique_ptr<TreeNode> root;
    int currentPosition = 0;
    unordered_map<string,int> linieLex;

    int insertHelper(unique_ptr<TreeNode>& node, const string& id) {
        if (!node) {
            node = make_unique<TreeNode>(id, currentPosition++);
            return node->position;
        }
        if (id < node->identifier) return insertHelper(node->left, id);
        else if (id > node->identifier) return insertHelper(node->right, id);
        else return node->position;
    }

    void saveHelper(ofstream& file, const unique_ptr<TreeNode>& node, int &linie) {
        if (node) {
            saveHelper(file, node->left, linie);
            int leftPos = node->left ? node->left->position : -1;
            int rightPos = node->right ? node->right->position : -1;
            file << node->identifier << ","
                 << node->position << ","
                 << leftPos << ","
                 << rightPos << "\n";
            linieLex[node->identifier] = linie++;
            saveHelper(file, node->right, linie);
        }
    }

public:
    int insert(const string& id) {
        return insertHelper(root, id);
    }

    void saveToFile(const string& filename) {
        ofstream file(filename);
        int linie = 1;
        if (file.is_open()) {
            file << "Identificator,Pozitie,Stanga,Dreapta\n";
            saveHelper(file, root, linie);
            file.close();
        } else {
            cerr << "Eroare la deschiderea fisierului TS!\n";
        }
    }

    const unordered_map<string,int>& getLinieLexMap() const {
        return linieLex;
    }
};

struct FIPEntry {
    string token;
    string type;
    int codAtom;
    int nrTs;
};

class FIP {
private:
    vector<FIPEntry> entries;
public:
    void addEntry(const string& token, const string& type, int codAtom, int nrTS) {
        entries.push_back({token, type, codAtom, nrTS});
    }

    void saveToFile(const string& filename, const unordered_map<string,int>& tsLines) {
        ofstream file(filename);
        if (file.is_open()) {
            file << "Token,Tip,NrTS,CodAtom,PosTS\n";
            for (const auto& entry : entries) {
                file << entry.token << ","
                     << entry.type << ","
                     << entry.nrTs << ","
                     << entry.codAtom << ",";
                auto it = tsLines.find(entry.token);
                if (it != tsLines.end())
                    file << it->second;
                else
                    file << -1;
                file << "\n";
            }
            file.close();
        } else {
            cerr << "Eroare la deschiderea fisierului FIP!\n";
        }
    }
};

TS ts;
FIP fip;
vector<string> errors;
vector<Atom> atoms_table;
int lastID = 1;

/* cod pentru KEYWORD/OP/SEP etc. */
int getCodAtom(const string& val) {
    for (auto &a : atoms_table)
        if (a.value == val) return a.cod;
    int cod = ++lastID;
    atoms_table.push_back(Atom(val, cod));
    return cod;
}

%}

HEADER     "#include"[ \t]+"<"[a-zA-Z0-9_./]+">"
USING      "using"[ \t]+"namespace"[ \t]+"std;"
KEYWORD    "int"|"double"|"float"|"void"|"struct"|"if"|"else"|"while"|"cin"|"cout"|"return"|"cattimp"|"executa"|"sfcattimp"
IDENTIFIER [a-zA-Z_][a-zA-Z0-9_]*
DECIMAL    [1-9][0-9]*([0-9']*[0-9])?(l|u|z|lu|ul|llu|ull|ll|uz|zu)?
HEXA       0[xX][0-9a-fA-F]([0-9a-fA-F']*[0-9a-fA-F])?(l|u|z|lu|ul|llu|ull|ll|uz|zu)?
REAL       [0-9]+"."[0-9]+
WS         [ \t\r]+
OPERATOR   \+|\-|\*|\/|=|<=|>=|==|!=|<<|>>|<|>
SEPARATOR  \(|\)|\{|\}|;|,|\[|\]

%%

{HEADER}    {  }
{USING}     {  }

{WS}        {  }

\n          { line++; }

{KEYWORD}   {
                int codAtom = getCodAtom(yytext);
                fip.addEntry(yytext, "KEYWORD", codAtom, -1);

                if (strcmp(yytext, "int") == 0) return T_INT;
                if (strcmp(yytext, "double") == 0) return T_DOUBLE;
                if (strcmp(yytext, "void") == 0) return T_VOID;
                if (strcmp(yytext, "float") == 0) return T_FLOAT;
                if (strcmp(yytext, "struct") == 0) return T_STRUCT;
                if (strcmp(yytext, "if") == 0) return T_IF;
                if (strcmp(yytext, "else") == 0) return T_ELSE;
                if (strcmp(yytext, "while") == 0) return T_WHILE;
                if (strcmp(yytext, "cin") == 0) return T_CIN;
                if (strcmp(yytext, "cout") == 0) return T_COUT;
                if (strcmp(yytext, "return") == 0) return T_RETURN;
                if (strcmp(yytext, "cattimp") == 0) return T_CATTIMP;
                if (strcmp(yytext, "executa") == 0) return T_EXECUTA;
                if (strcmp(yytext, "sfcattimp") == 0) return T_SFCATTIMP;
            }

{IDENTIFIER} {
                int posTS = ts.insert(yytext);
                fip.addEntry(yytext, "ID", 0, posTS);
                return T_ID;
             }

{DECIMAL}|{HEXA}|{REAL} {
                int posTS = ts.insert(yytext);
                fip.addEntry(yytext, "CONST", 1, posTS);
                return T_CONST;
             }

{OPERATOR}  {
                int codAtom = getCodAtom(yytext);
                fip.addEntry(yytext, "OP", codAtom, -1);
                if (yytext[1] == '\0') {
                    return yytext[0];
                }
                if (strcmp(yytext, "<=") == 0) return T_LE;
                if (strcmp(yytext, ">=") == 0) return T_GE;
                if (strcmp(yytext, "==") == 0) return T_EQ;
                if (strcmp(yytext, "!=") == 0) return T_NE;
                if (strcmp(yytext, "<<") == 0) return T_SHL;
                if (strcmp(yytext, ">>") == 0) return T_SHR;

            }

{SEPARATOR} {
                int codAtom = getCodAtom(yytext);
                fip.addEntry(yytext, "SEP", codAtom, -1);
                return yytext[0];
            }

.           {
                string err = "Eroare lexicala la linia " +
                              to_string(line) +
                              ": caracter necunoscut '" +
                              string(yytext) + "'";
                errors.push_back(err);
            }

%%

int main(int argc, char **argv)
{
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            cerr << "Nu se poate deschide " << argv[1] << "\n";
            return 1;
        }
    }
    cout << "Incepere analiza sintactica...\n";
    if (yyparse() == 0) {
        cout << "Analiza sintactica: OK\n";
    } else {
        cout << "Analiza sintactica: EROARE la linia " << line << ".\n";
    }

    ts.saveToFile("ts.csv");
    fip.saveToFile("fip.csv", ts.getLinieLexMap());

    for (const auto& e : errors)
        cout << e << "\n";

    cout << "\nAnaliza completa. TS si FIP salvate.\n";
    return 0;
}
