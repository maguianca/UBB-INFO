#include "reader.hpp"
#include "automat.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    if(argc < 2)
        throw std::runtime_error("Please provide the reader type as a command line argument(console or file).");
    std::string readerType = argv[1];
    if (readerType == "file" && argc < 3)
        throw std::runtime_error("Please provide the file name as a command line argument when using file reader type.");
    std::string fileName;
    if (readerType == "file") {
        fileName = argv[2];
    }

    Reader reader(readerType, fileName);
    Automat automat = reader.read();
    std::cout << "Automat successfully created." << std::endl;


    std::cout << "Alegeti ce doriti sa fie afisat despre automat:" << std::endl;
    std::cout << "1. Multimea starilor" << std::endl;
    std::cout << "2. Alfabet" << std::endl;
    std::cout << "3. Tranzitii" << std::endl;
    std::cout << "4. Stari finale" << std::endl;
    std::cout << "5. Verificare daca o secventa este acceptata de automat" << std::endl;
    std::cout << "6. Identificarea celui mai lung prefix care este acceptat de automat" << std::endl;
    int user_choice;
    std::cin >> user_choice;

    // Accessing automat properties
    const auto& states = automat.getStates();
    const auto& alphabet = automat.getAlphabet();
    const auto& transitions = automat.getTransitions();
    const auto& startState = automat.getStartState();
    const auto& acceptStates = automat.getAcceptStates();

    switch(user_choice) {
        case 1:
            std::cout << "States: ";
            for (const auto& state : states) {
                std::cout << state << " ";
            }
            std::cout << std::endl;
            break;
        case 2:
            std::cout << "Alphabet: ";
            for (const auto& symbol : alphabet) {
                std::cout << symbol << " ";
            }
            std::cout << std::endl;
            break;
        case 3:
            std::cout << "Transitions: " << std::endl;
            for (const auto& transition : transitions) {
                std::cout << std::get<0>(transition) << " --" << std
                ::get<1>(transition) << "--> " << std::get<2>(transition) << std::endl;
            }
            break;
        case 4:
            std::cout << "Accept States: ";
            for (const auto& acceptState : acceptStates) {
                std::cout << acceptState << " ";
            }
            std::cout << std::endl;
            break;
        case 5: {
            std::string sequence;
            std::cout << "Enter the sequence to check: ";
            std::cin >> sequence;
            if (automat.isAccepted(sequence)) {
                std::cout << "The sequence is accepted by the automat." << std::endl;
            } else {
                std::cout << "The sequence is not accepted by the automat." << std::endl;
            }
            break;
        }
        case 6: {
            std::string sequence;
            std::cout << "Enter the sequence for which you want to find the longest prefix: ";
            std::cin >> sequence;
            std::string longestPrefix = automat.getLongestPrefix(sequence);
            if (!longestPrefix.empty()) {
                std::cout << "Longest prefix accepted by the automat: " << longestPrefix << std::endl;
            } else {
                std::cout << "No accepted prefix found." << std::endl;
            }
            break;
        }
        default:
            std::cout << "Invalid choice." << std::endl;
    }
    return 0;
}