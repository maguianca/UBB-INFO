#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <cctype>
#include <map>
#include <algorithm>

using namespace std;
class Atom {
public:
    string value;
    int cod;
    Atom(const string& val, const int &cod) : value(val), cod(cod) {}
};

class Symbol {
protected:
    set<string> symbols;
public:
    void loadFile(const string& filename) {
        ifstream fin(filename);
        if (!fin) {
            cerr << "Eroare la deschiderea fisierului " << filename << "\n";
            return;
        }
        string s;
        while (fin >> s) symbols.insert(s);
        fin.close();
    }
    bool contains(const string& s) const {
        return symbols.find(s) != symbols.end();
    }
};

class Keyword : public Symbol {};
class Operator : public Symbol {};
class Separator : public Symbol {};

class AtomiLexicali {
private:
    Keyword keywords;
    Operator operators;
    Separator separators;
    vector<Atom> all_atoms;
    vector<Atom>atoms_table;
    int lastID=0;
    vector<string> errors;
public:
    AtomiLexicali(const Keyword& kw, const Operator& op, const Separator& sep)
            : keywords(kw), operators(op), separators(sep) {
            atoms_table.push_back(Atom("ID",0));
            atoms_table.push_back(Atom("CONST",1));
            lastID=1;
    }

    void lexicalAnalyze(const string& filename) {
        ifstream fin(filename);
        if (!fin) {
            cerr << "Eroare: nu s-a putut deschide fisierul " << filename << "\n";
            return;
        }

        string code, line;
        while (getline(fin, line)) {
            code += line + '\n';
        }
        fin.close();

        int i = 0;
        while (i < code.size()) {
            char c = code[i];
            if (isspace(c)) { i++; continue; }

            // Identificatori / cuvinte cheie
            if (isalpha(c) || c == '_') {
                string word;
                while (i < code.size() && (isalnum(code[i]) || code[i] == '_')) {
                    word += code[i++];
                }
                int cod;
                if (keywords.contains(word)) {
                    //cuvant cheie
                    auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                      [&](const Atom& a){ return a.value == word; });
                    if (it == atoms_table.end()) {
                        lastID++;
                        cod = lastID;
                        atoms_table.push_back(Atom(word,cod));
                    } else {
                        cod = it->cod;
                    }
                }
                all_atoms.push_back(Atom(word,cod));
                continue;
            }

            // Constante numerice
            if (isdigit(c)) {
                string number;
                while (i < code.size() && isdigit(code[i])) number += code[i++];
                if (i < code.size() && code[i] == '.') {
                    number += '.';
                    i++;
                    while (i < code.size() && isdigit(code[i])) number += code[i++];
                }
                all_atoms.push_back(Atom(number,1));
                continue;
            }

            // Operatori
            string op(1, c);
            if ((c == '<' || c == '>') && i+1 < code.size() && code[i+1] == c) {
                op += code[i+1];
                i++;
            }
            if (operators.contains(op)) {
                auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                  [&](const Atom& a){ return a.value == op; });
                int cod;
                if(it == atoms_table.end()) {
                    lastID++;
                    cod = lastID;
                    atoms_table.push_back(Atom(op,cod));
                } else {
                    cod = it->cod;
                }
                all_atoms.push_back(Atom(op,cod));
                i++;
                continue;
            }

            // Separatori
            string sep(1, c);
            if (separators.contains(sep)) {
                auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                  [&](const Atom& a){ return a.value == sep; });
                int cod;
                if(it == atoms_table.end()) {
                    lastID++;
                    cod = lastID;
                    atoms_table.push_back(Atom(sep,cod));
                } else {
                    cod = it->cod;
                }
                all_atoms.push_back(Atom(sep,cod));
                i++;
                continue;
            }

            errors.push_back("Atom necunoscut: '" + string(1, c) + "'");
            i++;
        }
    }

    void saveToFile(const string& filename) {
        ofstream fout(filename);
        fout<<"Atom Lexical\tCod Atom\n-------------------------------\n";
        for (const auto& a : atoms_table) {
            fout << a.value <<"\t"<<a.cod<< "\n";
        }
        fout.close();
    }

    void printAtoms() {
        for (const auto& a : all_atoms) cout << a.value << "\n";
    }

    void printErrors() {
        for (const auto& e : errors) cout << e << "\n";
    }
};


int main() {
    Keyword kw;
    Operator op;
    Separator sep;

    kw.loadFile("cuvinte_cheie.txt");
    op.loadFile("operatori.txt");
    sep.loadFile("separatori.txt");

    AtomiLexicali lexer(kw, op, sep);
    lexer.lexicalAnalyze("data.txt");

    cout << "=== Atomi lexicali ===\n";
    lexer.printAtoms();

    lexer.saveToFile("atomiLexicali.txt");

    cout << "\n=== Erori lexicale ===\n";
    lexer.printErrors();

    return 0;
}
