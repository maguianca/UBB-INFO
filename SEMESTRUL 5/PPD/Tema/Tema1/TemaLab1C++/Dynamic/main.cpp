#include <iostream>
#include <fstream>
#include <string>
#include "Vertical.h"
#include "Horizontal.h"
#include "Block.h"
#include "Sequential.h"
#include "Delta.h"
#include <cstring>
int N, M, n, p;
int** matrix;
int** convolutionMatrix;

void readInput(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) { std::cerr << "Cannot open input file.\n"; exit(1); }

    file >> N >> M >> n >> p;

    matrix = new int*[N];
    for (int i = 0; i < N; i++) matrix[i] = new int[M];

    convolutionMatrix = new int*[n];
    for (int i = 0; i < n; i++) convolutionMatrix[i] = new int[n];

    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            file >> matrix[i][j];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            file >> convolutionMatrix[i][j];

    file.close();
}

bool filesAreEqual(const std::string& path1, const std::string& path2) {
    std::ifstream f1(path1, std::ios::binary | std::ios::ate);
    std::ifstream f2(path2, std::ios::binary | std::ios::ate);

    if (!f1.is_open() || !f2.is_open()) {
        std::cerr << "Error: couldn't open one of the files.\n";
        return false;
    }

    if (f1.tellg() != f2.tellg())
        return false;

    f1.seekg(0);
    f2.seekg(0);

    const std::size_t BUFFER_SIZE = 4096;
    char buffer1[BUFFER_SIZE];
    char buffer2[BUFFER_SIZE];

    while (f1 && f2) {
        f1.read(buffer1, BUFFER_SIZE);
        f2.read(buffer2, BUFFER_SIZE);

        std::streamsize bytesRead = f1.gcount();
        if (bytesRead != f2.gcount()) return false;

        if (std::memcmp(buffer1, buffer2, bytesRead) != 0)
            return false;
    }

    return true;
}

int main(int argc, char** argv) {
    /*if (argc < 3) {
        std::cerr << "Usage: Memory.exe <P> <config_path>\n";
        return 1;
    }*/

    //std::string configPath = argv[2];

    readInput("configuratie_100054.txt");
    p=16;
    //p=std::stoi(argv[1]);
    Vertical vertical(N, M, n, p, matrix, convolutionMatrix, "result_vertical_dinamic.txt");
    vertical.run();

    Horizontal horizontal(N, M, n, p, matrix, convolutionMatrix, "result_horizontal_dinamic.txt");
    horizontal.run();

    Block block(N, M, n, p, matrix, convolutionMatrix, "result_block_dinamic.txt");
    block.run();

    Sequential seq(N, M, n, matrix, convolutionMatrix, "result_sequential_dinamic.txt");
    seq.run();

    Delta delta(N, M, n, p, matrix, convolutionMatrix, "result_delta_dinamic.txt");
    delta.run();

    //std::cout<< filesAreEqual("result_sequential.txt","result_delta.txt");
    //std::cout<< filesAreEqual("result_sequential.txt","result_block.txt");
    //std::cout<< filesAreEqual("result_sequential.txt","result_horizontal.txt");
    //std::cout<< filesAreEqual("result_sequential.txt","result_vertical.txt");

    for (int i = 0; i < N; i++) delete[] matrix[i];
    delete[] matrix;

    for (int i = 0; i < n; i++) delete[] convolutionMatrix[i];
    delete[] convolutionMatrix;

    std::cout << "Finished.\n";
    return 0;
}
