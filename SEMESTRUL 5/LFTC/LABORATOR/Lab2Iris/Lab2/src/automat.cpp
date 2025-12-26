#include "automat.hpp"
#include <tuple>
#include <iostream>
#include <set>
#include <algorithm>

Automat::Automat(const std::vector<std::string>& states,
                 const std::vector<std::string>& alphabet,
                 const std::vector<std::tuple<std::string, std::string, std::string>>& transitions,
                 const std::string& startState,
                 const std::vector<std::string>& acceptStates)
    : states_(states),
      alphabet_(alphabet),
      startState_(startState),
      acceptStates_(acceptStates),
      transitions_(transitions) {}

bool Automat::isAccepted(const std::string& sequence) const {
    std::string currentState = startState_;
    if(currentState.front() == '\n'){
        currentState.erase(0, 1);
    }
    std::string seq = sequence;
    if(seq.back() == '\n'){
        seq.pop_back();
    }

    if(checkForNonDeterminism() == true) {
        std::throw_with_nested(std::runtime_error("Automatul este nedeterminist!"));
    }

    if (seq == "EPS") {
        std::cout << "Secventa EPS detectata.\n";
        // acceptăm doar dacă starea de start este și stare finală
        return std::find(acceptStates_.begin(), acceptStates_.end(), currentState) != acceptStates_.end();
    }

    for (char symbol : seq) {
        std::string sym(1, symbol);
        std::cout << "Current state: " << currentState << ", processing symbol: " << sym << std::endl;
        bool transitionFound = false;
        std::cout << "Sym:" << sym << std::endl;
        std::cout << "CurrentState:" << currentState << std::endl;
        for (const auto& transition : transitions_) {
            if (std::get<0>(transition) == currentState && std::get<2>(transition) == sym) {
                currentState = std::get<1>(transition);
                if(currentState.front() == '\n'){
                    currentState.erase(0, 1);
                }
                transitionFound = true;
                break;
            }
        }
        if (!transitionFound) {
            return false; // No valid transition found
        }
    }
    return std::find(acceptStates_.begin(), acceptStates_.end(), currentState) != acceptStates_.end();
}





bool Automat::checkForNonDeterminism() const {
    for (const auto& state : states_) {
        for (const auto& symbol : alphabet_) {
            int transitionCount = 0;
            for (const auto& transition : transitions_) {
                if (std::get<0>(transition) == state && std::get<2>(transition) == symbol) {
                    transitionCount++;
                    if (transitionCount > 1) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

std::set<std::string> Automat::epsilonClosure(const std::set<std::string>& states) const {
    std::set<std::string> closure = states;
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& [from, to, sym] : transitions_) {
            if (sym == "ε" || sym.empty()) {
                if (closure.count(from) && !closure.count(to)) {
                    closure.insert(to);
                    changed = true;
                }
            }
        }
    }
    return closure;
}


bool Automat::isAcceptedNFA(const std::string& sequence) const {

    std::set<std::string> currentStates = { startState_ };
    currentStates = epsilonClosure(currentStates);

    std::string seq = sequence;
    if (!seq.empty() && seq.back() == '\n') seq.pop_back();

    for (char symbol : seq) {
        std::string sym(1, symbol);
        std::set<std::string> nextStates;

        for (const std::string& state : currentStates) {
            for (const auto& [from, to, transSym] : transitions_) {
                if (from == state && transSym == sym) {
                    nextStates.insert(to);
                }
            }
        }

        if (nextStates.empty())
            return false; // no transitions → dead end

        currentStates = epsilonClosure(nextStates);
    }

    for (const std::string& state : currentStates) {
        if (std::find(acceptStates_.begin(), acceptStates_.end(), state) != acceptStates_.end())
            return true;
    }
    return false;
}

std::string Automat::getLongestPrefix(const std::string& sequence) const {
    std::string prefix = "";
    std::string currentSequence = "";

    std::string currentState = startState_;
    if(currentState.front() == '\n'){
        currentState.erase(0, 1);
    }
    std::string seq = sequence;
    if(seq.back() == '\n'){
        seq.pop_back();
    }

    if(checkForNonDeterminism() == true) {
        std::throw_with_nested(std::runtime_error("Automatul este nedeterminist!"));
    }


    for (char symbol : seq) {
        std::string sym(1, symbol);
        std::cout << "Current state: " << currentState << ", processing symbol: " << sym << std::endl;
        bool transitionFound = false;
        std::cout << "Sym:" << sym << std::endl;
        std::cout << "CurrentState:" << currentState << std::endl;
        for (const auto& transition : transitions_) {
            if (std::get<0>(transition) == currentState && std::get<2>(transition) == sym) {
                currentSequence += sym;
                currentState = std::get<1>(transition);
                if(std::find(acceptStates_.begin(), acceptStates_.end(), currentState) != acceptStates_.end()) {
                    prefix = currentSequence;
                }
                if(currentState.front() == '\n'){
                    currentState.erase(0, 1);
                }
                transitionFound = true;
                break;
            }
        }
        if (!transitionFound) {
            return prefix; // No valid transition found
        }
    }
    return prefix;
}