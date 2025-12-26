#include <iostream>
#include <fstream>
#include <mpi.h>
#include <vector>
#include <algorithm>
#include <string>
#include <chrono>
using namespace std;

pair<vector<unsigned char>, unsigned char>
addition(const vector<unsigned char>& num1, const vector<unsigned char>& num2, unsigned char carry) {
    int n = num1.size();
    vector<unsigned char> result(n);
    for (int i = 0; i < n; ++i) {
        int sum = num1[i] + num2[i] + carry;
        result[i] = sum % 10;
        carry = sum / 10;
    }
    return { result, carry };
}

vector<unsigned char> read_number(const string& filename, int& N_out) {
    ifstream fin(filename);
    int N;
    fin >> N;
    N_out = N;
    vector<unsigned char> num(N);
    for (int i = 0; i < N; i++) {
        int d; fin >> d;
        num[i] = static_cast<unsigned char>(d);
    }
    reverse(num.begin(), num.end());
    return num;
}

void varianta2_scatter_gather(int rank, int size,
    const string& f1, const string& f2, const string& fout_name)
{
    vector<unsigned char> A, B;
    int N = 0, chunk = 0;
    if (rank == 0) {
        int N1, N2;
        A = read_number(f1, N1);   
        B = read_number(f2, N2);  
        N = max(N1, N2);


        A.resize(N, 0);
        B.resize(N, 0);

        if (size > 0 && (N % size) != 0) {
            int newN = ((N / size) + 1) * size;
            A.resize(newN, 0);
            B.resize(newN, 0);
            N = newN;
        }
        chunk = (size > 0 ? N / size : 0);
    }

    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&chunk, 1, MPI_INT, 0, MPI_COMM_WORLD);

    vector<unsigned char> localA(chunk), localB(chunk), localResult(chunk);
    MPI_Scatter(A.data(), chunk, MPI_UNSIGNED_CHAR, localA.data(), chunk, MPI_UNSIGNED_CHAR, 0, MPI_COMM_WORLD);
    MPI_Scatter(B.data(), chunk, MPI_UNSIGNED_CHAR, localB.data(), chunk, MPI_UNSIGNED_CHAR, 0, MPI_COMM_WORLD);

    const int TAG_CARRY = 5;
    unsigned char carry = 0;

    if (size == 1) {
        for (int i = 0; i < chunk; ++i) {
            int s = localA[i] + localB[i] + carry;
            localResult[i] = (unsigned char)(s % 10);
            carry = (unsigned char)(s / 10); 
        }
    }
    else {
        if (rank == 0) {
            for (int i = 0; i < chunk; ++i) {
                int s = localA[i] + localB[i] + carry;
                localResult[i] = (unsigned char)(s % 10);
                carry = (unsigned char)(s / 10); 
            }
            MPI_Ssend(&carry, 1, MPI_UNSIGNED_CHAR, 1, TAG_CARRY, MPI_COMM_WORLD);
            MPI_Recv(&carry, 1, MPI_UNSIGNED_CHAR, size - 1, TAG_CARRY, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        else {
            MPI_Recv(&carry, 1, MPI_UNSIGNED_CHAR, rank - 1, TAG_CARRY, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            for (int i = 0; i < chunk; ++i) {
                int s = localA[i] + localB[i] + carry;
                localResult[i] = (unsigned char)(s % 10);
                carry = (unsigned char)(s / 10);
            }
            int next = (rank + 1) % size;
            MPI_Ssend(&carry, 1, MPI_UNSIGNED_CHAR, next, TAG_CARRY, MPI_COMM_WORLD);
        }
    }

    vector<unsigned char> gathered;
    if (rank == 0) gathered.resize(N);
    MPI_Gather(localResult.data(), chunk, MPI_UNSIGNED_CHAR,
        gathered.data(), chunk, MPI_UNSIGNED_CHAR,
        0, MPI_COMM_WORLD);

    if (rank == 0) {
        ofstream fout(fout_name);
        if (carry) fout << (int)carry << " ";
        for (int i = N - 1; i >= 0; --i)
            fout << (int)gathered[i] << " ";
        fout << "\n";
    }
}

bool equal_files_v2(const string& file1, const string& file2) {
    ifstream f1(file1);
    ifstream f2(file2);
    if (!f1 || !f2) return false;

    string line1, line2;
    while (getline(f1, line1) && getline(f2, line2)) {
        if (line1 != line2) return false;
    }
    return f1.eof() && f2.eof();
}
int main_var2(int argc, char** argv) {
    auto start = chrono::high_resolution_clock::now();
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    string filename1 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar1.txt";
    string filename2 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar2.txt";
    string filename3 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar3Varianta2.txt";
    string file_test = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar3.txt";
    varianta2_scatter_gather(rank, size, filename1, filename2, filename3);

    MPI_Finalize();
    auto end = chrono::high_resolution_clock::now();
    auto totalTime = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
    cout << "Timp: " << totalTime << " ns" << endl;
    if (equal_files_v2(filename3, file_test)) {
        cout << "Fisierele corespund" << endl;
    }
    else {
        cout << "Fisierele nu corespund" << endl;
    }
    return 0;
}



