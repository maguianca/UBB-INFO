//
// Created by magui on 10/19/2025.
//
#ifndef VERTICAL_H
#define VERTICAL_H

#include <string>

class Vertical {
private:
    int N, M, n, p;
    int** matrix;
    int** convMatrix;
    int** resultMatrix;
    std::string filename;

public:
    Vertical(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename);
    ~Vertical();
    void run();
    void computeSection(int startCol, int endCol);
    void writeToFile();
};

#endif // VERTICAL_H
