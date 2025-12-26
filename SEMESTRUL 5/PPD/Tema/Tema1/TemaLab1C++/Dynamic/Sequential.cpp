//
// Created by magui on 10/19/2025.
//
#include "Sequential.h"
#include <iostream>
#include <fstream>
#include <chrono>

Sequential::Sequential(int N, int M, int n, int** inputMatrix, int** inputConv, const std::string& filename)
        : N(N), M(M), n(n), filename(filename)
{
    matrix = inputMatrix;
    convMatrix = inputConv;

}

Sequential::~Sequential() {
}

void Sequential::compute(int** resultMatrix) {
    const int w    = n / 2;
    const int rMax = N - 1;
    const int cMax = M - 1;
    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < M; ++col) {
            long long sum = 0;
            for (int ki = -w; ki <= w; ++ki) {
                int r = row + ki;
                if (r < 0)      r = 0;
                else if (r > rMax) r = rMax;

                for (int kj = -w; kj <= w; ++kj) {
                    int c = col + kj;
                    if (c < 0)      c = 0;
                    else if (c > cMax) c = cMax;

                    sum += matrix[r][c] *convMatrix[ki + w][kj + w];
                }
            }
            resultMatrix[row][col] = sum;
        }
    }
}

void Sequential::writeToFile(int** resultMatrix) {
    std::ofstream writer(filename);
    if (!writer) {
        std::cerr << "Error opening file for writing.\n";
        return;
    }
    writer << "\nFinal Result is " << resultMatrix[N/2][M/2] << "\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            writer << resultMatrix[i][j] << " ";
        }
        writer << "\n";
    }
    writer.close();
}
void Sequential::run() {
    int** resultMatrix = new int*[N];
    for (int i = 0; i < N; i++) {
        resultMatrix[i] = new int[M];
        for (int j = 0; j < M; j++)
            resultMatrix[i][j] = 0;
    }

    auto start = std::chrono::high_resolution_clock::now();
    compute(resultMatrix);
    auto end = std::chrono::high_resolution_clock::now();
    writeToFile(resultMatrix);

    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    std::cout << "Secvential: " << duration << " ns\n";

    for (int i = 0; i < N; i++) delete[] resultMatrix[i];
    delete[] resultMatrix;
}
