//
// Created by magui on 10/19/2025.
//
#ifndef HORIZONTAL_H
#define HORIZONTAL_H
#include "my_barier.h"
#include <barrier>
#include <functional>
#include <string>

class Horizontal {
private:
    int N, M, n, p;
    int** matrix;
    int** convMatrix;
    std::string filename;

public:
    Horizontal(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename);
    ~Horizontal();
    void run();
    void computeSection(int startRow, int endRow, my_barrier& barrier);
    void writeToFile();
};

#endif // HORIZONTAL_H