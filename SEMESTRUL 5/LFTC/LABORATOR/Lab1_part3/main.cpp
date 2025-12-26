#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <cctype>
#include <algorithm>
#include <memory>
#include <map>
#include <unordered_map>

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
    int currentPosition;
    unordered_map<string,int>linieLex;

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
            saveHelper(file, node->left,linie);
            int leftPos = node->left ? node->left->position : -1;
            int rightPos = node->right ? node->right->position : -1;
            file << node->identifier << ","
                 << node->position << ","
                 << leftPos << ","
                 << rightPos << "\n";
            linieLex[node->identifier] = linie++;
            saveHelper(file, node->right,linie);
        }
    }

public:
    TS() : root(nullptr), currentPosition(0) {}
    int insert(const string& id) {
        return insertHelper(root, id);
    }

    void saveToFile(const string& filename) {
        ofstream file(filename);
        int linie=1;
        if (file.is_open()) {
            file << "Identificator,Pozitie,Stanga,Dreapta\n";
            saveHelper(file, root,linie);
            file.close();
        } else {
            cerr << "Eroare la deschiderea fisierul TS!" << endl;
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
    void addEntry(const string& token, const string& type,int codAtom,int nrTS) {
        entries.push_back({token, type, codAtom,nrTS});
    }

    void saveToFile(const string& filename,unordered_map<string,int>copy) {
        ofstream file(filename);
        if (file.is_open()) {
            file << "Token,Tip,NrTS,CodAtom,PosTS\n";
            for (const auto& entry : entries) {
                file << entry.token << ","
                     << entry.type << ","
                     << entry.nrTs << ","
                     << entry.codAtom <<","
                     << copy[entry.token]<<"\n";
            }
            file.close();
        } else {
            cerr << "Eroare la deschiderea fisierului FIP" << endl;
        }
    }
};

class AtomiLexicali {
private:
    Keyword keywords;
    Operator operators;
    Separator separators;
    int lastID=1;
    vector<string> errors;
    vector<Atom>atoms_table;

    TS ts;
    FIP fip;

public:
    AtomiLexicali(const Keyword& kw, const Operator& op, const Separator& sep)
            : keywords(kw), operators(op), separators(sep) {
    }
    void lexicalAnalyze(const string& filename) {
        ifstream fin(filename);
        if (!fin) { cerr << "Eroare: nu s-a putut deschide fisierul " << filename << "\n"; return; }

        string code, line;
        while (getline(fin, line)) code += line + '\n';
        fin.close();

        int i = 0;
        while (i < code.size()) {
            char c = code[i];
            if (isspace(c)) { i++; continue; }

            // Identificatori / cuvinte cheie
            if (isalpha(c) || c == '_') {
                string word;
                while (i < code.size() && (isalnum(code[i]) || code[i] == '_')) word += code[i++];
                int codAtom;

                auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                  [&](const Atom& a){ return a.value == word; });
                

                if (keywords.contains(word)) {
                    if (it == atoms_table.end()) {
                        lastID++;
                        codAtom = lastID;
                        atoms_table.push_back(Atom(word, codAtom));
                    } else {
                        codAtom = it->cod;
                    }
                    fip.addEntry(word, "KEYWORD", codAtom, -1); 
                } else {
                    //ID
                    if (it == atoms_table.end()) {
                        atoms_table.push_back(Atom(word, 0));
                    }
                    int posTS = ts.insert(word);
                    fip.addEntry(word, "ID", 0, posTS);
                }
                continue;
            }

            // Constante numerice
            if (isdigit(c)) {
                string number;
                while (i < code.size() && isdigit(code[i])) number += code[i++];
                if (i < code.size() && code[i] == '.') { number += '.'; i++; while(i<code.size() && isdigit(code[i])) number += code[i++]; }
                
                auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                  [&](const Atom& a){ return a.value == number; });
                if (it == atoms_table.end()) {
                    atoms_table.push_back(Atom(number, 1));
                } 

                int posTS = ts.insert(number); 
                fip.addEntry(number, "CONST",1, posTS);
                continue;
            }

            // Operatori
            string op(1, c);
            if ((c == '<' || c == '>') && i+1 < code.size() && code[i+1] == c) { op += code[i+1]; i++; }

            if (operators.contains(op)) {
                int codAtom;
                auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                  [&](const Atom& a){ return a.value == op; });
                if(it == atoms_table.end()) { lastID++; codAtom = lastID; atoms_table.push_back(Atom(op,codAtom)); }
                else codAtom = it->cod;

                fip.addEntry(op, "OP", codAtom, -1);
                i++;
                continue;
            }

            // Separatori
            string sep(1, c);
            if (separators.contains(sep)) {
                int codAtom;
                auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                  [&](const Atom& a){ return a.value == sep; });
                if(it == atoms_table.end()) { lastID++; codAtom = lastID; atoms_table.push_back(Atom(sep,codAtom)); }
                else codAtom = it->cod;

                fip.addEntry(sep, "SEP", codAtom, -1);
                i++;
                continue;
            }

            errors.push_back("Atom necunoscut: '" + string(1, c) + "'");
            i++;
        }
    }
    void saveAll() {
        ts.saveToFile("ts.csv");
        fip.saveToFile("fip.csv",ts.getLinieLexMap());
    }

    void printErrors() {
        for(const auto& e : errors) cout << e << "\n";
    }
};

int main() {
    Keyword kw; kw.loadFile("cuvinte_cheie.txt");
    Operator op; op.loadFile("operatori.txt");
    Separator sep; sep.loadFile("separatori.txt");

    AtomiLexicali lexer(kw,op,sep);
    lexer.lexicalAnalyze("data.txt");

    lexer.saveAll();
    lexer.printErrors();

    cout << "\nAnaliza completa.TS si FIP salvat.\n";

    return 0;
}
