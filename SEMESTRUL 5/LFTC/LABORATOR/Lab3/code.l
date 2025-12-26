%option noyywrap

%{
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
KEYWORD    "int"|"double"|"void"|"struct"|"if"|"else"|"while"|"cin"|"cout"|"return"|"cattimp"|"executa"|"sfcattimp"
IDENTIFIER [a-zA-Z_][a-zA-Z0-9_]*
DECIMAL    [1-9][0-9]*([0-9']*[0-9])?(l|u|z|lu|ul|llu|ull|ll|uz|zu)?
HEXA       0[xX][0-9a-fA-F]([0-9a-fA-F']*[0-9a-fA-F])?(l|u|z|lu|ul|llu|ull|ll|uz|zu)?
REAL       [0-9]+"."[0-9]+
WS         [ \t\r]+
OPERATOR   \+|\-|\*|\/|=|<=|>=|==|!=|<<|>>|<|>
SEPARATOR  \(|\)|\{|\}|;|,|\[|\]

%%

{HEADER}    { /* nimic */ }
{USING}     { /* nimic */ }

{WS}        { /* nimic */ }

\n          { line++; }

{KEYWORD}   {
                int codAtom = getCodAtom(yytext);
                fip.addEntry(yytext, "KEYWORD", codAtom, -1);
            }

{IDENTIFIER} {
                int posTS = ts.insert(yytext);
                fip.addEntry(yytext, "ID", 0, posTS);
             }

{DECIMAL}|{HEXA}|{REAL} {
                int posTS = ts.insert(yytext);
                fip.addEntry(yytext, "CONST", 1, posTS);
             }

{OPERATOR}  {
                int codAtom = getCodAtom(yytext);
                fip.addEntry(yytext, "OP", codAtom, -1);
            }

{SEPARATOR} {
                int codAtom = getCodAtom(yytext);
                fip.addEntry(yytext, "SEP", codAtom, -1);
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

    yylex();   // ./scanner input.txt

    ts.saveToFile("ts.csv");
    fip.saveToFile("fip.csv", ts.getLinieLexMap());

    for (const auto& e : errors)
        cout << e << "\n";

    cout << "\nAnaliza completa. TS si FIP salvate.\n";
    return 0;
}
