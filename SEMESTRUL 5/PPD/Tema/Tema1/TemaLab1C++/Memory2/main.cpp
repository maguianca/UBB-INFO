//
// Created by magui on 10/24/2025.
//
#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>
#include <vector>
#include <cmath>
#include <cstring>
using namespace std;

#define MAXN 10000
#define MAXK 101

int N = 0, M = 0, n = 0, p = 1;
int matrix[MAXN][MAXN];
int resultMatrix[MAXN][MAXN];
int convMatrix[MAXK][MAXK];

void readFromFile(const string& filename) {
    ifstream file(filename);
    if (!file) { cerr << "Cannot open input file.\n"; exit(1); }
    file >> N >> M >> n >> p;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            file >> matrix[i][j];

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            file >> convMatrix[i][j];
}

void writeToFile(const string& filename) {
    ofstream file(filename);
    if (!file) { cerr << "Cannot open output file.\n"; return; }

    file << "\nFinal Result is " << resultMatrix[N/2][M/2] << "\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j)
            file << resultMatrix[i][j] << " ";
        file << "\n";
    }
}

bool filesAreEqual(const string& path1, const string& path2) {
    ifstream f1(path1, ios::binary | ios::ate);
    ifstream f2(path2, ios::binary | ios::ate);
    if (!f1.is_open() || !f2.is_open()) return false;

    streamsize s1 = f1.tellg(), s2 = f2.tellg();
    if (s1 != s2) return false;

    f1.seekg(0); f2.seekg(0);
    const size_t BUF = 4096;
    char b1[BUF], b2[BUF];
    while (f1 && f2) {
        f1.read(b1, BUF); f2.read(b2, BUF);
        streamsize r1 = f1.gcount(), r2 = f2.gcount();
        if (r1 != r2) return false;
        if (memcmp(b1, b2, (size_t)r1) != 0) return false;
    }
    return true;
}

void computeSequential() {
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            resultMatrix[i][j] = 0;

    int w    = n / 2;
    int rMax = N - 1;
    int cMax = M - 1;

    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < M; ++col) {
            int sum = 0;
            for (int ki = -w; ki <= w; ++ki) {
                int r = row + ki;
                if (r < 0) r = 0; else if (r > rMax) r = rMax;

                for (int kj = -w; kj <= w; ++kj) {
                    int c = col + kj;
                    if (c < 0) c = 0; else if (c > cMax) c = cMax;

                    sum += matrix[r][c] * convMatrix[ki + w][kj + w];
                }
            }
            resultMatrix[row][col] = sum;
        }
    }
}

class Block {
    int N, M, n, p;
    string filename;
public:
    Block(int N, int M, int n, int p, const string& filename)
            : N(N), M(M), n(n), p(p), filename(filename) {}

    void computeBlock(int startRow, int endRow, int startCol, int endCol) {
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

    void run() {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
                resultMatrix[i][j] = 0;

        vector<thread> threads;

        int blocksPerDim = (int)std::sqrt((double)p);
        if (blocksPerDim * blocksPerDim < p) blocksPerDim++;

        int rowsPerBlock = N / blocksPerDim;
        int colsPerBlock = M / blocksPerDim;

        int threadCount = 0;

        auto startTime = chrono::high_resolution_clock::now();

        for (int i = 0; i < blocksPerDim && threadCount < p; i++) {
            for (int j = 0; j < blocksPerDim && threadCount < p; j++) {
                int startRow = i * rowsPerBlock;
                int endRow = (i == blocksPerDim - 1) ? N : (startRow + rowsPerBlock);

                int startCol = j * colsPerBlock;
                int endCol = (j == blocksPerDim - 1) ? M : (startCol + colsPerBlock);

                threads.emplace_back(&Block::computeBlock, this, startRow, endRow, startCol, endCol);
                threadCount++;
            }
        }

        for (auto& t : threads) t.join();
        auto endTime = chrono::high_resolution_clock::now();
        writeToFile(filename);
        auto duration = chrono::duration_cast<chrono::nanoseconds>(endTime - startTime).count();
        cout << "Block: " << duration << "\n";
    }
};

class Vertical {
    int N, M, n, p;
    string filename_;
public:
    Vertical(int N, int M, int n, int p, const string& filename)
            : N(N), M(M), n(n), p(p), filename_(filename) {}

    void computeSection(int startCol, int endCol) {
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

    void run() {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
                resultMatrix[i][j] = 0;

        auto startTime = chrono::high_resolution_clock::now();
        int threadsCount = p <= 0 ? 1 : (p > M ? M : p);
        vector<thread> threads;
        threads.reserve(threadsCount);

        int colsPerThread = M / threadsCount;
        int extra = M % threadsCount;
        int startCol = 0;

        for (int i = 0; i < threadsCount; ++i) {
            int take = colsPerThread + (i < extra ? 1 : 0);
            int endCol = startCol + take;
            if (startCol < endCol) {
                threads.emplace_back(&Vertical::computeSection, this, startCol, endCol);
            }
            startCol = endCol;
        }

        for (auto& t : threads) t.join();
        auto endTime = chrono::high_resolution_clock::now();
        writeToFile(filename_);
        auto duration = chrono::duration_cast<chrono::nanoseconds>(endTime - startTime).count();
        cout << "Vertical: " << duration << "\n";
    }
};

class Horizontal {
    int N, M, n, p;
    string filename;
public:
    Horizontal(int N, int M, int n, int p, const string& filename)
            : N(N), M(M), n(n), p(p), filename(filename) {}

    void computeSection(int startRow, int endRow) {
        const int w    = n / 2;
        const int rMax = N- 1;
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

    void run() {
        auto startTime = chrono::high_resolution_clock::now();
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
                resultMatrix[i][j] = 0;

        int threadsCount = p <= 0 ? 1 : (p > N ? N : p);
        vector<thread> threads;
        threads.reserve(threadsCount);

        int rowsPerThread = N / threadsCount;
        int extra = N % threadsCount;
        int startRow = 0;

        for (int i = 0; i < threadsCount; ++i) {
            int take = rowsPerThread + (i < extra ? 1 : 0);
            int endRow = startRow + take;
            if (startRow < endRow) {
                threads.emplace_back(&Horizontal::computeSection, this, startRow, endRow);
            }
            startRow = endRow;
        }

        for (auto& t : threads) t.join();
        auto endTime = chrono::high_resolution_clock::now();
        writeToFile(filename);
        auto duration = chrono::duration_cast<chrono::nanoseconds>(endTime - startTime).count();
        cout << "Horizontal: " << duration << "\n";
    }
};

class Delta {
    int N, M, n, p;
    string filename;
public:
    Delta(int N, int M, int n, int p, const string& filename)
            : N(N), M(M), n(n), p(p), filename(filename) {}

    void computeDelta(int threadId, int threadsCount) {
        const int w    = n / 2;
        const int rMax = N - 1;
        const int cMax = M - 1;

        for (int row = 0; row < N; ++row) {
            for (int col = 0; col < M; ++col) {
                long long idx = 1LL * row * M + col;
                if ((int)(idx % threadsCount) != threadId) continue;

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

    void run() {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
                resultMatrix[i][j] = 0;

        int threadsCount =p;

        auto startTime = chrono::high_resolution_clock::now();

        vector<thread> threads;
        threads.reserve(threadsCount);
        for (int t = 0; t < threadsCount; ++t) {
            threads.emplace_back(&Delta::computeDelta, this, t, threadsCount);
        }
        for (auto& th : threads) th.join();
        auto endTime = chrono::high_resolution_clock::now();
        writeToFile(filename);
        auto duration = chrono::duration_cast<chrono::nanoseconds>(endTime - startTime).count();
        cout << "Delta: " << duration << "\n";
    }
};

int main(int argc, char** argv) {
    string in  = (argc >= 3 ? argv[2] : "configuratie_100054.txt");
    readFromFile(in);
    if( argc >=3) p = std::atoi(argv[1]);

    auto t0 = chrono::high_resolution_clock::now();
    computeSequential();
    auto t1 = chrono::high_resolution_clock::now();
    writeToFile("result_sequential.txt");
    cout << "Secvential: "
         << chrono::duration_cast<chrono::nanoseconds>(t1 - t0).count()
         << "\n";

    Block blk(N, M, n, p, "result_block.txt");
    blk.run();

    Vertical ver(N, M, n, p, "result_vertical.txt");
    ver.run();

    Horizontal hor(N, M, n, p, "result_horizontal.txt");
    hor.run();

    Delta del(N, M, n, p, "result_delta.txt");
    del.run();

    //cout << "Seq vs Block equal? "      << (filesAreEqual("result_sequential.txt","result_block.txt") ? 1 : 0) << "\n";
    //cout << "Seq vs Vertical equal? "   << (filesAreEqual("result_sequential.txt","result_vertical.txt") ? 1 : 0) << "\n";
    //cout << "Seq vs Horizontal equal? " << (filesAreEqual("result_sequential.txt","result_horizontal.txt") ? 1 : 0) << "\n";
    //cout << "Seq vs Delta equal? "      << (filesAreEqual("result_sequential.txt","result_delta.txt") ? 1 : 0) << "\n";

    cout << "Done.\n";
    return 0;
}
