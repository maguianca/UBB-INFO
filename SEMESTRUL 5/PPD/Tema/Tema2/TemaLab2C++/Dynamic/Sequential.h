//
// Created by magui on 10/19/2025.
//
#pragma once
#include <string>

class Sequential {
private:
    const int N, M, n;
    int** matrix;
    int** convMatrix;
    std::string filename;
public:
    Sequential(int N, int M, int n, int** inputMatrix, int** inputConv, const std::string& filename);
    ~Sequential();
    void run();
    void compute();
    void writeToFile() const;
};

