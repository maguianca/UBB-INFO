//
// Created by magui on 10/19/2025.
//
#include "Horizontal.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <chrono>

Horizontal::Horizontal(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename)
        : N(N), M(M), n(n), p(p), matrix(inputMatrix), convMatrix(inputConv), filename(filename)
{
    resultMatrix = new int*[N];
    for (int i = 0; i < N; i++)
        resultMatrix[i] = new int[M]{0};
}

Horizontal::~Horizontal() {
    for (int i = 0; i < N; i++) {
        delete[] resultMatrix[i];
    }
    delete[] resultMatrix;
}

void Horizontal::computeSection(int startRow, int endRow) {
    const int w    = n / 2;
    const int rMax = N - 1;
    const int cMax = M - 1;

    for (int row = startRow; row < endRow; ++row) {
        for (int col = 0; col < M; ++col) {
            int sum = 0;
            for (int ki = -w; ki <= w; ++ki) {
                int r = row + ki;
                if (r < 0) r = 0;
                else if (r > rMax) r = rMax;

                for (int kj = -w; kj <= w; ++kj) {
                    int c = col + kj;
                    if (c < 0) c = 0;
                    else if (c > cMax) c = cMax;

                    sum += matrix[r][c] * convMatrix[ki + w][kj + w];
                }
            }
            resultMatrix[row][col] = sum;
        }
    }
}

void Horizontal::writeToFile() {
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

void Horizontal::run() {
    std::vector<std::thread> threads;
    int rowsPerThread = N / p;
    int remainingRows = N % p;
    int startRow = 0;

    auto startTime = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < p; i++) {
        int endRow = startRow + rowsPerThread + (remainingRows-- > 0 ? 1 : 0);
        threads.push_back(std::thread(&Horizontal::computeSection, this, startRow, endRow));
        startRow = endRow;
    }

    for (auto& t : threads) {
        t.join();
    }
    auto endTime = std::chrono::high_resolution_clock::now();
    writeToFile();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();
    std::cout << "Horizontal: " << duration << " ns\n";
}

