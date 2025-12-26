//
// Created by magui on 10/19/2025.
//
#include "Horizontal.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <chrono>
#include <algorithm>

Horizontal::Horizontal(int N, int M, int n, int p, int** inputMatrix, int** inputConv, const std::string& filename)
        : N(N), M(M), n(n), p(std::max(1, std::min(p, N))), matrix(inputMatrix), convMatrix(inputConv), filename(filename)
{
}
Horizontal::~Horizontal() {}

void Horizontal::computeSection(int start, int end, my_barrier& barrier) {
    try {
        int* margin_top = new int[M];
        int* margin_buttom = new int[M];
        int index_start = (start > 0) ? start - 1 : start;
        int index_end = (end < N) ? end : (N - 1);
        std::copy(matrix[index_start], matrix[index_start] + M, margin_top);
        std::copy(matrix[index_end], matrix[index_end] + M, margin_buttom);

        barrier.wait();

        int* line_prev    = new int[M];
        int* line_current = new int[M];
        int* line_next    = new int[M];
        int* computed     = new int[M];

        std::copy(margin_top, margin_top + M, line_prev);
        std::copy(matrix[start], matrix[start] + M, line_current);
        if (start + 1 < end) {
            std::copy(matrix[start + 1], matrix[start + 1] + M, line_next);
        } else {
            std::copy(margin_buttom, margin_buttom + M, line_next);
        }
        delete[] margin_top;
        delete[] margin_buttom;

        for (int row = start; row < end; ++row) {
            for (int col = 0; col < M; ++col) {
                int colLeft = (col > 0) ? col - 1 : 0;
                int colRight = (col + 1 < M) ? col + 1 : M - 1;
                long sum = 0;
                sum += (long)line_prev[colLeft]  * convMatrix[0][0];
                sum += (long)line_prev[col]      * convMatrix[0][1];
                sum += (long)line_prev[colRight] * convMatrix[0][2];
                sum += (long)line_current[colLeft]  * convMatrix[1][0];
                sum += (long)line_current[col]      * convMatrix[1][1];
                sum += (long)line_current[colRight] * convMatrix[1][2];
                sum += (long)line_next[colLeft]  * convMatrix[2][0];
                sum += (long)line_next[col]      * convMatrix[2][1];
                sum += (long)line_next[colRight] * convMatrix[2][2];
                computed[col] = (int)sum;
            }
            std::copy(computed, computed + M, matrix[row]);
            if (row + 1 < end) {
                int* tmp_ptr = line_prev;
                line_prev = line_current;
                line_current = line_next;
                line_next = tmp_ptr;
                if (row + 2 < end) {
                    std::copy(matrix[row + 2], matrix[row + 2] + M, line_next);
                } else {
                    std::copy(margin_buttom, margin_buttom + M, line_next);
                }
            }
        }
        delete[] line_prev;
        delete[] line_current;
        delete[] line_next;
        delete[] computed;

    } catch (const std::exception& e) {
        std::cerr << "Eroare in task-ul de convolutie: " << e.what() << std::endl;
    }
}

void Horizontal::writeToFile() {
    std::ofstream writer(filename);
    if (!writer) {
        std::cerr << "Error opening file for writing: " << filename << "\n";
        return;
    }

    writer << "\nFinal Result is " << matrix[N/2][M/2] << "\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            writer << matrix[i][j] << ' ';
        }
        writer << '\n';
    }
    writer.close();
}

void Horizontal::run() {
    auto startTime = std::chrono::high_resolution_clock::now();

    int threadsCount = std::max(1, std::min(p, N));
    my_barrier barrier(threadsCount);

    int rowsPerThread = N / threadsCount;
    int extra = N % threadsCount;
    int startRow = 0;
    std::vector<std::thread> threads;
    threads.reserve(threadsCount);

    for (int t = 0; t < threadsCount; ++t) {
        int endRow = startRow + rowsPerThread + (t < extra ? 1 : 0);
        threads.emplace_back(&Horizontal::computeSection, this, startRow, endRow, std::ref(barrier));
        startRow = endRow;
    }

    for (auto& th : threads) th.join();

    auto endTime = std::chrono::high_resolution_clock::now();
    writeToFile();
    auto durationNs = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();
    std::cout << "Horizontal: " << durationNs << " ns\n";
}


