//
// Created by magui on 10/19/2025.
//
#ifndef SEQUENTIAL_H
#define SEQUENTIAL_H

#include <string>

class Sequential {
private:
    int N, M, n, p;
    int** matrix;
    int** convMatrix;
    int** resultMatrix;
    std::string filename;
public:
    Sequential(int N, int M, int n, int** inputMatrix, int** inputConv, const std::string& filename);
    ~Sequential();
    void run();
    void writeToFile(int** resultMatrix);
    void compute(int** resultMatrix);
};

#endif // SEQUENTIAL_H
