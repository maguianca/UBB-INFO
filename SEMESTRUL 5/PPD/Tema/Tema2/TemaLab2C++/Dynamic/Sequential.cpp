//
// Created by magui on 10/19/2025.
//
// Sequential.cpp
#include "Sequential.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <algorithm>

Sequential::Sequential(int N, int M, int n, int** inputMatrix, int** inputConv, const std::string& filename)
        : N(N), M(M), n(n), filename(filename)
{
    matrix = inputMatrix;
    convMatrix = inputConv;
    if (n != 3) {
        throw std::invalid_argument("Implementarea secventiala in-place este configurata pentru k = 3.");
    }
}

Sequential::~Sequential() {}

void Sequential::compute() {
    std::vector<int> line_prev(M), line_current(M), line_next(M);

    std::copy(matrix[0], matrix[0] + M, line_prev.begin());
    std::copy(matrix[0], matrix[0] + M, line_current.begin());
    std::copy(matrix[(N > 1) ? 1 : 0], matrix[(N > 1) ? 1 : 0] + M, line_next.begin());

    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < M; ++col) {
            int colLeft  = (col > 0) ? col - 1 : 0;
            int colRight = (col + 1 < M) ? col + 1 : M - 1;

            long long sum =
                    (long long)line_prev[colLeft]   * convMatrix[0][0] + (long long)line_prev[col] * convMatrix[0][1] +  (long long)line_prev[colRight] * convMatrix[0][2] +
                    (long long)line_current[colLeft]* convMatrix[1][0] + (long long)line_current[col]    * convMatrix[1][1] + (long long)line_current[colRight]   * convMatrix[1][2] +
                    (long long)line_next[colLeft]   * convMatrix[2][0] + (long long)line_next[col]       * convMatrix[2][1] +  (long long)line_next[colRight]  * convMatrix[2][2];

            matrix[row][col] = (int)sum;
        }
        if (row + 1 < N) {
            line_prev.swap(line_current);
            line_current.swap(line_next);
            int index_next = (row + 2 < N) ? (row + 2) : (N - 1);
            std::copy(matrix[index_next], matrix[index_next] + M, line_next.begin());
        }
    }
}


void Sequential::writeToFile() const {
    std::ofstream writer(filename);
    if (!writer) {
        std::cerr << "Error opening file for writing.\n";
        return;
    }
    writer << "\nFinal Result is " << matrix[N/2][M/2] << "\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) writer << matrix[i][j] << ' ';
        writer << '\n';
    }
    writer.close();
}

void Sequential::run() {
    auto start = std::chrono::high_resolution_clock::now();
    compute();
    auto end   = std::chrono::high_resolution_clock::now();
    writeToFile();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    std::cout << "Secvential: " << duration << " ns\n";
}
