//
// Created by magui on 10/19/2025.
//
#ifndef BLOCK_H
#define BLOCK_H

#include <string>

class Block {
private:
    int N, M, n, p;
    int** matrix;
    int** convMatrix;
    int** resultMatrix;
    std::string filename;

public:
    Block(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename);
    ~Block();

    void run();
    void computeBlock(int startRow, int endRow, int startCol, int endCol);
    void writeToFile();
};

#endif

