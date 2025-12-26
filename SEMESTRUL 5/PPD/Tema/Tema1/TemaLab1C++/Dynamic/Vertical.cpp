#include "Vertical.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <chrono>

Vertical::Vertical(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename)
        : N(N), M(M), n(n), p(p), matrix(inputMatrix), convMatrix(inputConv), filename(filename)
{
    resultMatrix = new int*[N];
    for (int i = 0; i < N; i++) {
        resultMatrix[i] = new int[M];
        for (int j = 0; j < M; j++)
            resultMatrix[i][j] = 0;
    }
}

Vertical::~Vertical() {
    for (int i = 0; i < N; i++)
        delete[] resultMatrix[i];
    delete[] resultMatrix;

}

void Vertical::computeSection(int startCol, int endCol) {
    const int w = n / 2;
    const int rMax = N - 1;
    const int cMax = M - 1;

    for (int row = 0; row < N; ++row) {
        for (int col = startCol; col < endCol; ++col) {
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

void Vertical::writeToFile() {
    std::ofstream writer(filename);
    if (!writer) {
        std::cerr << "Error opening file for writing.\n";
        return;
    }

    writer << "\nFinal Result is " << resultMatrix[N/2][M/2] << "\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++)
            writer << resultMatrix[i][j] << " ";
        writer << "\n";
    }

    writer.close();
}

void Vertical::run() {
    std::vector<std::thread> threads;
    int colsPerThread = M / p;
    int remainingCols = M % p;
    int startCol = 0;

    auto startTime = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < p; i++) {
        int endCol = startCol + colsPerThread + (remainingCols-- > 0 ? 1 : 0);
        threads.push_back(std::thread(&Vertical::computeSection, this, startCol, endCol));
        startCol = endCol;
    }

    for (auto& t : threads) t.join();
    auto endTime = std::chrono::high_resolution_clock::now();
    writeToFile();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();
    std::cout << "Vertical: " << duration << " ns\n";
}
