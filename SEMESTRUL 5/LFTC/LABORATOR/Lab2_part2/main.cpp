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
const char EPSILON = '@';
struct Key {
    string from;
    char symbol;
};
struct KeyCompare {
    bool operator()(const Key& x, const Key& y) const {
        if (x.from != y.from) return x.from < y.from;
        return x.symbol < y.symbol;
    }
};
class AF {
public:
    set<char> alfabet;
    set<string> stari;
    string stare_initiala;
    set<string> stari_finale;
    map<Key, set<string>, KeyCompare> tranzitii;

    void fisier_citire(const string& filename) {
        stari.clear();
        alfabet.clear();
        stari_finale.clear();
        tranzitii.clear();
        ifstream fin(filename);
        if (!fin.is_open()) {
            cerr << "Fisier neexistent" << endl;
            return;
        }
        int numar_stari, numar_stari_finale, numar_tranzitii,numar_alfabet;
        string stare, stare_curenta,stare_intermediara,symStr;
        string litera;
        char simbol;
        fin >> numar_stari;
        for (int i = 0; i < numar_stari; ++i) {
            fin >> stare;
            stari.insert(stare);
        }
        fin >> numar_alfabet;
        for (int i = 0; i < numar_alfabet; ++i) {
            fin >> litera;
            alfabet.insert(litera[0]);
        }
        fin >> numar_tranzitii;
        for (int i = 0; i < numar_tranzitii; ++i) {
            fin >> stare_curenta>>symStr>>stare_intermediara;
            if (symStr.size() == 1) simbol = symStr[0];
            else { cerr << "Simbol invalid: " << symStr << "\n"; continue; }
            auto &dest = tranzitii[{stare_curenta, simbol}];
            if (!dest.empty() && dest.count(stare_intermediara) == 1) {
                cerr << "Eroare: Automat nedeterminist! Tranzitie pentru ("
                     << stare_curenta << "," << simbol<<"->"<<stare_intermediara
                     << ")" << endl;
            }
            dest.insert(stare_intermediara);
        }
        fin >> stare_initiala;
        fin >> numar_stari_finale;
        for (int i = 0; i < numar_stari_finale; ++i) {
            fin >> stare;
            stari_finale.insert(stare);
        }
        fin.close();
    }

    bool determinist() const {
        if (!stari.count(stare_initiala)) return false;
        for (const auto& f : stari_finale) if (!stari.count(f)) return false;
        for (const auto &kv : tranzitii) {
            const Key &k = kv.first;
            const auto &dest = kv.second;

            if (!stari.count(k.from)) return false;
            for (const auto &d : dest) if (!stari.count(d)) return false;

            if (k.symbol == EPSILON) return false;
            if (!alfabet.count(k.symbol)) return false;
        }
        return true;
    }
    bool secventa(const string& s) const {
        if (!determinist()) {
            cerr << "Automat nedeterminist. S-a gasit epsilon!\n";
            return false;
        }
        if(s.size()==1 && s[0]==EPSILON){
            if(stari_finale.find(stare_initiala)!=stari_finale.end())
                return true;
            else
                return false;
        }
        string q = stare_initiala;
        for (char a : s) {
            auto it = tranzitii.find(Key{q, a});
            if (it == tranzitii.end() || it->second.empty()) return false;
            q = *it->second.begin();
        }
        return stari_finale.count(q) > 0;
    }

    string longest_prefix(const string& s) const {
        if (!determinist()) {
            cerr << "Automat nedeterminist. S-a gasit epsilon!\n";
            return "";
        }
        string q = stare_initiala;
        size_t best = string::npos;
        for (size_t i = 0; i < s.size(); ++i) {
            auto it = tranzitii.find(Key{q, s[i]});
            if (it == tranzitii.end() || it->second.empty()) break;
            q = *it->second.begin();
            if (stari_finale.count(q)) best = i;
        }
        return (best == string::npos) ? "" : s.substr(0, best + 1);
    }


};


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
class ConstanteIntregi: public AF{};
class ConstanteReale: public AF{};
class Identificatori: public AF{};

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
    ConstanteIntregi constanteIntregi;
    ConstanteReale constanteReale;
    Identificatori identificatori;
    int lastID=1;
    vector<string> errors;
    vector<Atom>atoms_table;

    TS ts;
    FIP fip;

public:
    AtomiLexicali(const Keyword& kw, const Operator& op, const Separator& sep,const ConstanteIntregi &ci,const ConstanteReale &cr, const Identificatori &id)
            : keywords(kw), operators(op), separators(sep), constanteIntregi(ci), constanteReale(cr), identificatori(id) {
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

            //directive include si using
            if (code.substr(i, 8) == "#include" || code.substr(i, 16) == "using namespace ") {
                string special_token = "";
                if (code.substr(i, 8) == "#include") {
                    special_token = code.substr(i, 8);
                    i += 8;
                    while (i < code.size() && code[i] != '\n') special_token += code[i++];

                } else if (code.substr(i, 16) == "using namespace ") {
                    special_token = code.substr(i, 16);
                    i += 16;
                    while (i < code.size() && code[i] != ';' && code[i] != '\n') special_token += code[i++];
                    if (i < code.size() && code[i] == ';') special_token += code[i++];
                }
                continue;
            }

            // Identificatori / Cuvinte cheie
            if (isalpha(c) || c == '_') {
                string word;
                while (i < code.size() && (isalnum(code[i]) || code[i] == '_')) {
                    word += code[i];
                    i=i+1;
                }

                if (identificatori.secventa(word)) {
                    string type = "ID";
                    int codAtom = 0;
                    int posTS = -1;

                    if (keywords.contains(word)) {
                        type = "KEYWORD";

                        auto it = find_if(atoms_table.begin(), atoms_table.end(),
                                          [&](const Atom& a){ return a.value == word; });

                        if (it == atoms_table.end()) {
                            lastID++;
                            codAtom = lastID;
                            atoms_table.push_back(Atom(word, codAtom));
                        } else {
                            codAtom = it->cod;
                        }
                    } else {
                        posTS = ts.insert(word);
                    }

                    fip.addEntry(word, type, codAtom, posTS);
                    continue;
                } else {
                    errors.push_back("Eroare la identificator/cuvant cheie: " + word);
                    continue;
                }
            }

            // constante numerice
            if (isdigit(c) || c == '.' || (c == '-' && i + 1 < (int)code.size() && (isdigit(code[i+1]) || code[i+1] == '.'))) {
                string word;
                while (i < code.size() && (isdigit(code[i]) || code[i] == '.')) {
                    word += code[i];
                    i=i+1;
                }

                if (constanteIntregi.secventa(word) || constanteReale.secventa(word)) {
                    string type = "CONST";
                    int codAtom = 1;
                    int posTS = ts.insert(word);

                    fip.addEntry(word, type, codAtom, posTS);
                    continue;
                } else {
                    errors.push_back("Eroare la constanta numerica: "+ word);
                    continue;
                }
            }

            //Operatori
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

            errors.push_back("Atom necunoscut: " + string(1, c));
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
    Keyword kw; kw.loadFile("C:\\LFTC\\Lab2_part2\\cmake-build-debug-mingw\\CMakeFiles\\cuvinte_cheie.txt");
    Operator op; op.loadFile("C:\\LFTC\\Lab2_part2\\cmake-build-debug-mingw\\CMakeFiles\\operatori.txt");
    Separator sep; sep.loadFile("C:\\LFTC\\Lab2_part2\\cmake-build-debug-mingw\\CMakeFiles\\separatori.txt");
    ConstanteIntregi ci; ci.fisier_citire("C:\\LFTC\\Lab2_part2\\cmake-build-debug-mingw\\CMakeFiles\\constante_intregi_af.txt");
    ConstanteReale cr; cr.fisier_citire("C:\\LFTC\\Lab2_part2\\cmake-build-debug-mingw\\CMakeFiles\\constante_reale_af.txt");
    Identificatori id; id.fisier_citire("C:\\LFTC\\Lab2_part2\\cmake-build-debug-mingw\\CMakeFiles\\identificatori_af.txt");

    AtomiLexicali lexer(kw,op,sep,ci,cr,id);
    lexer.lexicalAnalyze("C:\\LFTC\\Lab2_part2\\cmake-build-debug-mingw\\CMakeFiles\\data.txt");

    lexer.saveAll();
    lexer.printErrors();

    cout << "\nAnaliza completa.TS si FIP salvat.\n";

    return 0;
}
