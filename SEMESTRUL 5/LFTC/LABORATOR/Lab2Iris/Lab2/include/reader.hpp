#include "automat.hpp"
#include <string>

#ifndef READER_HPP
#define READER_HPP

class Reader {
    public:
        Reader(const std::string& readerType, const std::string& fileName);
        Automat read();
    private:
        std::string readerType_;
        std::string fileName_;
        Automat parseText(const std::string& text);
        std::vector<std::string> split(const std::string& text, char delimiter);
};

#endif