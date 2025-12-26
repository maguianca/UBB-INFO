#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <algorithm>
#include <sstream>
#include <fstream>
using namespace std;

struct Production {
    int id;
    string lhs;
    vector<string> rhs;
};

struct Item {
    int production_id;
    string lhs;
    vector<string> rhs;
    int dot_pos;
    string lookahead;

    bool operator<(const Item& other) const {
        if (production_id != other.production_id) return production_id < other.production_id;
        if (dot_pos != other.dot_pos) return dot_pos < other.dot_pos;
        return lookahead < other.lookahead;
    }
    bool operator==(const Item& other) const {
        return production_id == other.production_id && dot_pos == other.dot_pos && lookahead == other.lookahead;
    }
};

typedef set<Item> State;

struct Action {
    string type;
    int value;
};
const string EPS = "ε";

class LR1Parser {
private:
    vector<Production> productions;
    map<string, vector<int>> grammar_map;
    set<string> terminals;
    set<string> non_terminals;
    string internal_start_symbol;

    map<string, set<string>> first;
    vector<State> canonical_collection;
    map<pair<int, string>, Action> action_table;
    map<pair<int, string>, int> goto_table;

public:
    LR1Parser() {}

    string trim(const string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (string::npos == first) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }

    void loadGrammar(const string& raw_grammar) {
        stringstream ss(raw_grammar);
        string line;

        vector<pair<string, vector<string>>> temp_rules;
        string user_start_symbol = "";

        while (getline(ss, line)) {
            line = trim(line);
            if (line.empty()) continue;
            size_t arrow = line.find("->");
            if (arrow == string::npos) continue;

            string lhs = trim(line.substr(0, arrow));
            string rhs_str = line.substr(arrow + 2);

            if (user_start_symbol.empty()) user_start_symbol = lhs;

            stringstream rhs_ss(rhs_str);
            string segment;
            while (getline(rhs_ss, segment, '|')) {
                vector<string> symbols;
                stringstream segment_ss(segment);
                string sym;
                while (segment_ss >> sym) {
                    if (sym == EPS) continue;
                    symbols.push_back(sym);
                }
                temp_rules.push_back({lhs, symbols});
            }
        }

        if (user_start_symbol.empty()) throw runtime_error("Gramatica vida sau invalida!");

        // Augmentare
        internal_start_symbol = user_start_symbol + "'";
        Production augmented_rule;
        augmented_rule.id = 0;
        augmented_rule.lhs = internal_start_symbol;
        augmented_rule.rhs = { user_start_symbol };

        productions.push_back(augmented_rule);
        grammar_map[internal_start_symbol].push_back(0);
        non_terminals.insert(internal_start_symbol);

        int id_counter = 1;
        for (const auto& rule : temp_rules) {
            Production p;
            p.id = id_counter++;
            p.lhs = rule.first;
            p.rhs = rule.second;
            productions.push_back(p);
            grammar_map[p.lhs].push_back(p.id);
            non_terminals.insert(p.lhs);
        }

        for (const auto& p : productions) {
            for (const string& s : p.rhs) {
                if (non_terminals.find(s) == non_terminals.end()) terminals.insert(s);
            }
        }
        terminals.insert("$");
    }
    void computeFirst() {
        for (const auto& t : terminals) first[t] = {t};
        for (const auto& nt : non_terminals) first[nt] = {};
        bool changed = true;
        while (changed) {
            changed = false;
            for (const auto& prod : productions) {
                bool all_nullable = true;
                for (const string& sym : prod.rhs) {
                    if (first.find(sym) == first.end()) first[sym] = {};

                    size_t initial_size = first[prod.lhs].size();
                    bool current_symbol_is_nullable = false;

                    for (const string& f : first[sym]) {
                        if (f == EPS) {
                            current_symbol_is_nullable = true;
                        } else {
                            first[prod.lhs].insert(f);
                        }
                    }
                    if (first[prod.lhs].size() > initial_size) changed = true;
                    if (!current_symbol_is_nullable) {
                        all_nullable = false;
                        break;
                    }
                }
                if (all_nullable) {
                    if (first[prod.lhs].find(EPS) == first[prod.lhs].end()) {
                        first[prod.lhs].insert(EPS);
                        changed = true;
                    }
                }
            }
        }
    }
    set<string> getFirstOfSeq(const vector<string>& beta, const string& a) {
        set<string> result;
        bool all_nullable = true;
        for (const string& sym : beta) {
            if (terminals.count(sym)) {
                result.insert(sym);
                all_nullable = false;
                break;
            }
            bool sym_nullable = false;
            for (const string& x : first[sym]) {
                if (x ==EPS) sym_nullable = true;
                else result.insert(x);
            }
            if (!sym_nullable) {
                all_nullable = false;
                break;
            }
        }
        if (all_nullable) result.insert(a);
        return result;
    }

    State closure(State I) {
        bool changed = true;
        while (changed) {
            changed = false;
            State temp = I;
            for (const auto& item : temp) {
                if (item.dot_pos < item.rhs.size()) {
                    string B = item.rhs[item.dot_pos];
                    if (non_terminals.count(B)) {
                        vector<string> beta;
                        for (size_t i = item.dot_pos + 1; i < item.rhs.size(); ++i) beta.push_back(item.rhs[i]);
                        set<string> lookaheads = getFirstOfSeq(beta, item.lookahead);

                        for (int prod_id : grammar_map[B]) {
                            const Production& prod = productions[prod_id];
                            for (const string& b_look : lookaheads) {
                                Item new_item = {prod.id, prod.lhs, prod.rhs, 0, b_look};
                                if (I.find(new_item) == I.end()) {
                                    I.insert(new_item);
                                    changed = true;
                                }
                            }
                        }
                    }
                }
            }
        }
        return I;
    }

    State goto_state(const State& I, const string& X) {
        State J;
        for (const auto& item : I) {
            if (item.dot_pos < item.rhs.size() && item.rhs[item.dot_pos] == X) {
                Item next = item;
                next.dot_pos++;
                J.insert(next);
            }
        }
        return closure(J);
    }

    void buildTable() {
        Item start_item = {0, productions[0].lhs, productions[0].rhs, 0, "$"};
        State I0; I0.insert(start_item); I0 = closure(I0);
        canonical_collection.push_back(I0);

        int i = 0;
        while (i < canonical_collection.size()) {
            State current = canonical_collection[i];
            set<string> symbols;
            for (const auto& item : current) {
                if (item.dot_pos < item.rhs.size()) symbols.insert(item.rhs[item.dot_pos]);
            }

            for (const string& X : symbols) {
                State next = goto_state(current, X);
                if (next.empty()) continue;
                int next_idx = -1;
                for(int k=0; k<canonical_collection.size(); ++k) {
                    if(canonical_collection[k] == next) { next_idx = k; break; }
                }
                if (next_idx == -1) {
                    canonical_collection.push_back(next);
                    next_idx = canonical_collection.size() - 1;
                }
                if (terminals.count(X)) addAction(i, X, {"SHIFT", next_idx});
                else goto_table[{i, X}] = next_idx;
            }
            i++;
        }

        for (int k = 0; k < canonical_collection.size(); ++k) {
            for (const auto& item : canonical_collection[k]) {
                if (item.dot_pos == item.rhs.size()) {
                    if (item.production_id == 0) addAction(k, "$", {"ACCEPT", 0});
                    else addAction(k, item.lookahead, {"REDUCE", item.production_id});
                }
            }
        }
    }

    void addAction(int state, string sym, Action act) {
        if (action_table.count({state, sym})) {
            Action existing = action_table[{state, sym}];
            if (existing.type != act.type || existing.value != act.value) {
                throw runtime_error("CONFLICT in starea " + to_string(state) + " pe simbolul " + sym);
            }
        }
        action_table[{state, sym}] = act;
    }

    void parse(vector<string> input) {
        input.push_back("$");
        vector<int> stack;
        stack.push_back(0);
        int cursor = 0;

        cout << "\nAnaliza sintactica pentru secventa: ";
        for(size_t i=0; i<input.size()-1; ++i) cout << input[i] << " ";
        cout << "\n";

        while(true) {
            int state = stack.back();
            string token = input[cursor];

            if (!action_table.count({state, token})) {
                cout << "Eroare sintactica la tokenul: " << token << endl;
                return;
            }
            Action act = action_table[{state, token}];

            if (act.type == "SHIFT") {
                stack.push_back(act.value);
                cursor++;
            } else if (act.type == "REDUCE") {
                Production p = productions[act.value];
                cout << "Reduce " << p.lhs << " -> ";
                for(auto s : p.rhs) cout << s << " ";
                cout << endl;

                for(size_t k=0; k<p.rhs.size(); ++k) stack.pop_back();
                int top = stack.back();
                stack.push_back(goto_table[{top, p.lhs}]);
            } else if (act.type == "ACCEPT") {
                cout << "Succes! Secventa acceptata.\n";
                return;
            }
        }
    }
};

string readGrammarFromFile(const string& filename) {
    ifstream f(filename);
    if (!f.is_open()) {
        throw runtime_error("Nu s-a putut deschide fisierul de gramatica: " + filename);
    }
    stringstream buffer;
    buffer << f.rdbuf();
    return buffer.str();
}

vector<string> readInputFromFile(const string& filename) {
    ifstream f(filename);
    if (!f.is_open()) {
        throw runtime_error("Nu s-a putut deschide fisierul de intrare: " + filename);
    }

    vector<string> input_tokens;
    string token;
    while (f >> token) {
        input_tokens.push_back(token);
    }
    return input_tokens;
}

vector<string> readInputFromFIP(const string& filename) {
    ifstream f(filename);
    if (!f.is_open()) {
        throw runtime_error("Nu s-a putut deschide fisierul FIP: " + filename);
    }

    vector<string> input_tokens;
    string line;
    if(getline(f, line)) {
    }
    while (getline(f, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string segment;
        vector<string> row;
        while (getline(ss, segment, ',')) {
            row.push_back(segment);
        }
        if (row.size() < 2) continue;
        string tokenText = row[0];
        string tokenType = row[1];
        if (tokenType == "ID") {
            input_tokens.push_back("id");
        }
        else if (tokenType == "CONST") {
            input_tokens.push_back("const");
        }
        else {
            input_tokens.push_back(tokenText);
        }
    }

    return input_tokens;
}

void Part1() {
    LR1Parser parser;
    try {
        cout << "Se citeste gramatica din 'grammar.txt'...\n";
        string grammar = readGrammarFromFile("grammar_curs.txt");
        parser.loadGrammar(grammar);

        parser.computeFirst();
        parser.buildTable();
        cout << "Tabelul LR(1) construit cu succes.\n";

        cout << "Se citeste intrarea din 'input1.txt'...\n";
        vector<string> input = readInputFromFile("input_curs.txt");

        parser.parse(input);

    } catch (const exception& e) {
        cerr << "EROARE: " << e.what() << endl;
    }
}
void Part2(){
    LR1Parser parser;
    try {
        cout << "Se citeste gramatica din 'grammar2.txt'...\n";
        string grammar = readGrammarFromFile("grammar2.txt");
        parser.loadGrammar(grammar);

        parser.computeFirst();
        parser.buildTable();
        cout << "Tabelul LR(1) construit cu succes.\n";

        cout << "Se citeste intrarea din 'fip'...\n";
        vector<string> input = readInputFromFIP("fip2.csv");

        parser.parse(input);
    } catch (const exception& e) {
        cerr << "EROARE: " << e.what() << endl;
    }
}

int main(){
    //Part1();
    Part2();
    return 0;
}