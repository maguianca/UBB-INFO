#include "reader.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

Reader::Reader(const std::string& readerType, const std::string& fileName)
    : readerType_(readerType), fileName_(fileName) {}

Automat Reader::read() {
    if (this->readerType_ == "console") {
        std::string text;
        std::string line;

        std::cout << "Enter your text (press Enter twice to finish):\n";

        while (true) {
            std::getline(std::cin, line);
            if (line.empty()) break;           // stop when user enters a blank line
            text += line + '\n';               // keep newlines
        }

        std::cout << "\n--- Text read ---\n";
        std::cout << text;
        
        return parseText(text);
    }
    else{
        std::ifstream file(this->fileName_);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + this->fileName_);
        }
        std::string text((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
        file.close();
        return parseText(text);
    }
}

std::vector<std::string> Reader::split(const std::string& text, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(text);
    std::string item;

    while (std::getline(ss, item, delimiter)) {
        if (!item.empty()) {
            tokens.push_back(item);
        }
    }

    return tokens;
}

Automat Reader::parseText(const std::string& text) {
    // ! std::make_unique<Automat>(params);
    std::string stateText, alphabetText, transitionText, startStateText, acceptStatesText;
    for(int i = 0, section = 0; i < text.size(); ++i) {
        if(text[i] == '\n' && i + 1 < text.size() && text[i + 1] == '-') {
            ++section;
            ++i; // Skip the '-' character
            continue;
        }
        switch(section) {
            case 0:
                stateText += text[i];
                break;
            case 1:
                alphabetText += text[i];
                break;
            case 2:
                transitionText += text[i];
                break;
            case 3:
                startStateText += text[i];
                break;
            case 4:
                acceptStatesText += text[i];
                break;
            default:
                break;
        }
    }
    std::vector<std::string> states = split(stateText, ',');
    std::vector<std::string> alphabet = split(alphabetText, ',');
    if(acceptStatesText.front() == '\n'){
        acceptStatesText.erase(0, 1);
    }
    std::vector<std::string> endStates = split(acceptStatesText, ',');
    if(endStates[endStates.size()-1][endStates[endStates.size()-1].size()-1] == '\n'){
        endStates[endStates.size()-1].pop_back();
    }
    std::vector<std::tuple<std::string, std::string, std::string>> transitions;
    while(!transitionText.empty()) {
        size_t pos = transitionText.find('\n');
        std::string line;
        if (pos != std::string::npos) {
            line = transitionText.substr(0, pos);
            transitionText.erase(0, pos + 1);
        } else {
            line = transitionText;
            transitionText.clear();
        }
        std::vector<std::string> parts = split(line, ',');
        if (parts.size() == 3) {
            transitions.emplace_back(parts[0], parts[1], parts[2]);
        }
    }
    std::string startState = startStateText;
    
    return Automat(states, alphabet, transitions, startState, endStates);
}
