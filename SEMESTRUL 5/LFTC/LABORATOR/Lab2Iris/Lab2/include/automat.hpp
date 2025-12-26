#include <vector>
#include <string>
#include <set>

#ifndef AUTOMAT_HPP
#define AUTOMAT_HPP

class Automat {
    public:
        Automat(const std::vector<std::string>& states,
                const std::vector<std::string>& alphabet,
                const std::vector<std::tuple<std::string, std::string, std::string>>& transitions,
                const std::string& startState,
                const std::vector<std::string>& acceptStates);

        const std::vector<std::string>& getStates() const {
            return states_;
        }   
        const std::vector<std::string>& getAlphabet() const {
            return alphabet_;
        }
        const std::vector<std::tuple<std::string, std::string, std::string>>& getTransitions() const {
            return transitions_;
        }
        const std::string& getStartState() const {
            return startState_;
        }
        const std::vector<std::string>& getAcceptStates() const {
            return acceptStates_;
        }
        std::set<std::string> epsilonClosure(const std::set<std::string>& states) const;
        bool isAccepted(const std::string& sequence) const;
        bool isAcceptedNFA(const std::string& sequence) const;
        std::string getLongestPrefix(const std::string& sequence) const;
        std::string getLongestPrefixNFA(const std::string& sequence) const;

    private:
        std::vector<std::string> states_;
        std::vector<std::string> alphabet_;
        std::vector<std::tuple<std::string, std::string, std::string>> transitions_;
        std::string startState_;
        std::vector<std::string> acceptStates_;
        bool checkForNonDeterminism() const;
};

#endif