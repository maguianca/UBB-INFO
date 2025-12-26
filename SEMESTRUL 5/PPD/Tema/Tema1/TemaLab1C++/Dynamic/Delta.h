//
// Created by magui on 10/19/2025.
//
#ifndef DELTA_H
#define DELTA_H

#include <string>

class Delta {
private:
    int N, M, n, p;
    int** matrix;
    int** convMatrix;
    int** resultMatrix;
    std::string filename;

public:
    Delta(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename);
    ~Delta();
    void run();
    void computeDelta(int threadId);
    void writeToFile();
};

#endif // DELTA_H

