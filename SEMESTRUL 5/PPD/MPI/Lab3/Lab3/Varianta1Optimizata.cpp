#include <iostream>
#include <fstream>
#include <mpi.h>
#include <vector>
#include <algorithm>
#include <string>
#include <chrono>
using namespace std;

pair<vector<unsigned char>, unsigned char>
addition_var1_opt(const vector<unsigned char>& num1, const vector<unsigned char>& num2, unsigned char carry) {
    int size = num1.size();
    vector<unsigned char> result(size);
    for (int i = 0; i < size; ++i) {
        int sum = num1[i] + num2[i] + carry;
        result[i] = sum % 10;
        carry = sum / 10;
    }
    return { result, carry };
}
pair<vector<unsigned char>, unsigned char>
addition_carry_var1(const vector<unsigned char>& num1, unsigned char carry) {
    int size = num1.size();
    vector<unsigned char> result(size);
    for (int i = 0; i < size; ++i) {
        int sum = num1[i] + carry;
        result[i] = sum % 10;
        carry = sum / 10;
    }
    return { result, carry };
}
static vector<unsigned char> read_number_var1(const string& filename, int& N_out) {
    ifstream fin(filename);
    int N = 0; fin >> N; N_out = N;
    vector<unsigned char> v(N);
    for (int i = 0; i < N; ++i) {
        int d = 0; fin >> d; v[i] = (unsigned char)d;
    }
    reverse(v.begin(), v.end()); 
    return v;
}
void varianta1_opt(int rank, int size, const string& filename1, const string& filename2, const string& filename3) {
    const int MASTER = 0;

    if (rank == MASTER) {
        ifstream f1(filename1), f2(filename2);
        int N1, N2;
        f1 >> N1; f2 >> N2;
        int N = max(N1, N2);
        int dif1 = max(0, N - N1);
        int dif2 = max(0, N - N2);
        int workers = size - 1;
        int chunk_size = (N + workers - 1) / workers;

        ofstream fout(filename3);

        int id_proces_curent = workers;
        int remaining = N;
        while (remaining > 0) {
            int length = min(chunk_size, remaining);
            vector<unsigned char> seg1(length), seg2(length);

            for (int i = length - 1; i >= 0; --i) {
                int d1 = 0, d2 = 0;
                if (dif1 > 0) {
                    seg1[i] = 0; dif1--;
                }
                else if (f1 >> d1) seg1[i] = static_cast<unsigned char>(d1); else seg1[i] = 0;
                if (dif2 > 0) {
                    seg2[i] = 0; dif2--;
                }
                else if (f2 >> d2) seg2[i] = static_cast<unsigned char>(d2); else seg2[i] = 0;
            }

            MPI_Ssend(seg1.data(), length, MPI_UNSIGNED_CHAR, id_proces_curent, 0, MPI_COMM_WORLD);
            MPI_Ssend(seg2.data(), length, MPI_UNSIGNED_CHAR, id_proces_curent, 1, MPI_COMM_WORLD);

            id_proces_curent--;
            remaining -= length;
        }
        unsigned char carry_final = 0;
        MPI_Recv(&carry_final, 1, MPI_UNSIGNED_CHAR, workers, 3, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        if (carry_final)
            fout << (int)carry_final << " ";

        for (int id = workers; id >= 1; id--) {
            int idx = workers - id;
            int length = min(chunk_size, max(0, N - idx * chunk_size));
            vector<unsigned char> result(length);

            MPI_Recv(result.data(), length, MPI_UNSIGNED_CHAR, id, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            for (int i = length - 1; i >= 0; i--)
                fout << (int)result[i] << " ";
        }
        fout << endl;
    }
    else {
        MPI_Status status;

        MPI_Probe(0, 0, MPI_COMM_WORLD, &status);
        int length;
        MPI_Get_count(&status, MPI_UNSIGNED_CHAR, &length);

        vector<unsigned char> num1(length), num2(length);
        MPI_Recv(num1.data(), length, MPI_UNSIGNED_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(num2.data(), length, MPI_UNSIGNED_CHAR, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        unsigned char carry = 0;
        pair<vector<unsigned char>, unsigned char> sum_pair = addition_var1_opt(num1, num2, carry);
        vector<unsigned char> result = sum_pair.first;
        unsigned char new_carry = sum_pair.second;

       
        if (rank > 1) {
            MPI_Recv(&carry, 1, MPI_UNSIGNED_CHAR, rank - 1, 3, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            if (carry != 0) {
                sum_pair = addition_carry_var1(result, carry);
                result = sum_pair.first;
                unsigned char new_carry_final = sum_pair.second;
                if (new_carry_final > new_carry) new_carry = new_carry_final;
            }
        }

        if (rank == size - 1)
            MPI_Ssend(&new_carry, 1, MPI_UNSIGNED_CHAR, 0, 3, MPI_COMM_WORLD);
        else
            MPI_Ssend(&new_carry, 1, MPI_UNSIGNED_CHAR, rank + 1, 3, MPI_COMM_WORLD);

        MPI_Ssend(result.data(), length, MPI_UNSIGNED_CHAR, 0, 2, MPI_COMM_WORLD);

    }
}

bool equal_files_v1_opt(const string& file1, const string& file2) {
    ifstream f1(file1);
    ifstream f2(file2);
    if (!f1 || !f2) return false;

    string line1, line2;
    while (getline(f1, line1) && getline(f2, line2)) {
        if (line1 != line2) return false;
    }
    return f1.eof() && f2.eof();
}

int main_var1_opt(int argc, char** argv) {
    auto start = chrono::high_resolution_clock::now();
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    string filename1 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar1.txt";
    string filename2 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar2.txt";
    string filename3 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar3Varianta1Opt.txt";
    string file_test = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar3.txt";
    varianta1_opt(rank, size, filename1, filename2, filename3);

    MPI_Finalize();
    auto end = chrono::high_resolution_clock::now();
    auto totalTime = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
    cout << "Timp: " << totalTime << " ns" << endl;
    if (equal_files_v1_opt(filename3, file_test)) {
        cout << "Fisierele corespund" << endl;
    }
    else {
        cout << "Fisierele nu corespund" << endl;
    }
    return 0;
}



