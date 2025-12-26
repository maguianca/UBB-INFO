#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <set>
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

    void tastatura_citire() {
        stari.clear();
        alfabet.clear();
        stari_finale.clear();
        tranzitii.clear();
        int numar_stari, numar_stari_finale, numar_tranzitii,numar_alfabet;
        string stare, stare_curenta,stare_intermediara,symStr;
        char litera,simbol;
        cout << "Numar stari: ";
        cin >> numar_stari;
        cout << "Introduceti starile: ";
        for (int i = 0; i < numar_stari; ++i) {
            cin >> stare;
            stari.insert(stare);
        }
        cout << "Numar caractere alfabet: ";
        cin >> numar_alfabet;
        cout << "Caractere alfabet: ";
        for (int i = 0; i < numar_alfabet; ++i) {
            cin >> litera;
            alfabet.insert(litera);
        }
        cout << "Numar tranzitii: ";
        cin >> numar_tranzitii;
        cout << "Tranzitiile (stare curenta,simbol,stare finala): " << endl;
        for (int i = 0; i < numar_tranzitii; ++i) {
            cin >> stare_curenta>>symStr>>stare_intermediara;
            char simbol;
            if (symStr == "@") simbol = EPSILON;
            else if (symStr.size() == 1) simbol = symStr[0];
            else { cerr << "Simbol invalid: " << symStr << "\n"; continue; }
            auto &dest = tranzitii[{stare_curenta, simbol}];
            if (!dest.empty() && dest.count(stare_intermediara) == 1) {
                cerr << "Eroare: Automat nedeterminist! Tranzitie pentru ("
                     << stare_curenta << "," << simbol<<","<<stare_intermediara
                     << ")" << endl;
            }
            dest.insert(stare_intermediara);
        }
        cout << "Starea initiala: ";
        cin >> stare_initiala;
        cout << "Numar de stari finale: ";
        cin >> numar_stari_finale;
        cout << "Stari finale: ";
        for (int i = 0; i < numar_stari_finale; ++i) {
            cin >> stare;
            stari_finale.insert(stare);
        }
    }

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

    void get_stari() {
        cout << "\nStari: \n";
        for (const auto& st : stari) {
            cout << st << "\n";
        }
    }
    void get_alfabet() {
        cout << "\nAlfabet: \n";
        for (const auto& a : alfabet) {
            cout << a << "\n";
        }
    }
    void get_tranzitii() const {
        cout << "\nTranzitii:\n";
        for (const auto& kv : tranzitii) {
            const Key& k = kv.first;
            const auto& dest = kv.second;
            cout << "(" << k.from << ", "
                 << (k.symbol == EPSILON ? string("EPSILON") : string(1, k.symbol))
                 << ") -> ";
            for (const auto& d : dest) cout << d << " ";
            cout << "\n";
        }
    }

    void get_stari_finale() {
        cout << "\nStari finale: \n";
        for (const auto& st : stari_finale) {
            cout << st << "\n";
        }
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

void afisare_meniu_dupa_citire() {
    cout << "\n1. Afisare alfabet\n";
    cout << "2. Afisare stari\n";
    cout << "3. Afisare tranzitii\n";
    cout << "4. Afisare stari finale\n";
    cout << "5. Verifica secventa\n";
    cout << "6. Cel mai lung prefix\n";
    cout << "0. Iesire\n";
}
void afisare_meniu_citire() {
    cout << "\n1. Citire fisier\n";
    cout << "2. Citire tastatura\n";
}

int main() {
    AF af;
    int op;
    //string filename="C:\\LFTC\\Lab2_part1\\cmake-build-debug-mingw\\CMakeFiles\\descriere_semne.txt";
    string filename="C:\\LFTC\\Lab2_part1\\cmake-build-debug-mingw\\CMakeFiles\\test_constante.txt";
    afisare_meniu_citire();
    cin >> op;
    switch(op){
        case 1:
            af.fisier_citire(filename);
            break;
        case 2:
            af.tastatura_citire();
            break;
        default:
            af.tastatura_citire();
    }
    do {
        afisare_meniu_dupa_citire();
        cout << "Introduceti o optiune: \n";
        cin >> op;
        switch (op) {
            case 1:
                af.get_alfabet();
                break;
            case 2:
                af.get_stari();
                break;
            case 3:
                af.get_tranzitii();
                break;
            case 4:
                af.get_stari_finale();
                break;
            case 5: {
                string secventa;
                cout << "Introduceti secventa de verificat: \n";
                cin >> secventa;
                if (af.secventa(secventa)) {
                    cout << "Secventa este acceptata\n";
                } else {
                    cout << "Secventa nu este acceptata\n";
                }
                break;
            }
            case 6: {
                string secventa;
                cout << "Introduceti secventa: \n";
                cin >> secventa;
                string prefix = af.longest_prefix(secventa);
                cout << "Cel mai lung prefix acceptat: " << prefix << endl;
                break;
            }
            default:
                cout<<"Introduceti un numar valid";
        }
    } while (op != 0);

    return 0;
}