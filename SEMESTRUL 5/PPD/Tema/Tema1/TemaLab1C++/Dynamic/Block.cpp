#include "Block.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <cmath>
#include <chrono>

Block::Block(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename)
        : N(N), M(M), n(n), p(p), matrix(inputMatrix), convMatrix(inputConv), filename(filename)
{
    resultMatrix = new int*[N];
    for (int i = 0; i < N; i++)
        resultMatrix[i] = new int[M]{0};
}

Block::~Block() {
    for (int i = 0; i < N; i++)
        delete[] resultMatrix[i];
    delete[] resultMatrix;
}

void Block::computeBlock(int startRow, int endRow, int startCol, int endCol) {
    const int w    = n / 2;
    const int rMax = N - 1;
    const int cMax = M - 1;
    for (int row = startRow; row < endRow; ++row) {
        for (int col = startCol; col < endCol; ++col) {
            int sum = 0;
            for (int ki = -w; ki <= w; ++ki) {
                int r = row + ki;
                if (r < 0)      r = 0;
                else if (r > rMax) r = rMax;

                for (int kj = -w; kj <= w; ++kj) {
                    int c = col + kj;
                    if (c < 0)      c = 0;
                    else if (c > cMax) c = cMax;

                    sum += matrix[r][c] * convMatrix[ki + w][kj + w];
                }
            }
            resultMatrix[row][col] = sum;
        }
    }
}

void Block::writeToFile() {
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
}

void Block::run() {
    std::vector<std::thread> threads;

    int blocksPerDim = static_cast<int>(std::sqrt(p));
    if (blocksPerDim * blocksPerDim < p) blocksPerDim++;

    int rowsPerBlock = N / blocksPerDim;
    int colsPerBlock = M / blocksPerDim;

    int threadCount = 0;

    auto startTime = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < blocksPerDim && threadCount < p; i++) {
        for (int j = 0; j < blocksPerDim && threadCount < p; j++) {
            int startRow = i * rowsPerBlock;
            int endRow = (i == blocksPerDim - 1) ? N : (startRow + rowsPerBlock);

            int startCol = j * colsPerBlock;
            int endCol = (j == blocksPerDim - 1) ? M : (startCol + colsPerBlock);

            threads.push_back(std::thread(&Block::computeBlock, this, startRow, endRow, startCol, endCol));
            threadCount++;
        }
    }

    for (auto& t : threads) t.join();
    auto endTime = std::chrono::high_resolution_clock::now();
    writeToFile();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();
    std::cout << "Block: " << duration << " ns\n";
}
