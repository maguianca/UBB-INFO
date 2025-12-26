#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include <iomanip>
#include <map>
#include <algorithm>
#include <cmath>

using namespace std;
#define TAG_S 3     
#define TAG_V 4      
#define TAG_X 5     
#define TAG_R_V 6        
#define TAG_MAX 9     
int f(int numar, int x) {
    int y = numar;
    int suma = 0;
    while (y > 0) {
        suma += y % 10;
        y = y / 10;
    }
    if (suma >= x) {
        return numar / 2;
    }
    return numar * 2;
}
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, p;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    if (p < 2) {
        if (rank == 0) cout << "Eroare: Sunt necesare cel putin 2 procese." << endl;
        MPI_Finalize();
        return 0;
    }

    const int num_workers = p - 1;

    if (rank == 0) {
        int A, B, C, D;
        ifstream fin1("functie.txt");
        ifstream fin("input.txt");
        fin1 >> A >> B >> C >> D;
        MPI_Bcast(&A, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&B, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&C, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&D, 1, MPI_INT, 0, MPI_COMM_WORLD);
        int n;
        double x;
        if (!(fin >> n)) n = 0;
        int current = 1;
        int lungime = 0;
        int size = n / (p - 1);
        while (lungime < n) {
            vector<double>chunk;
            for (int i = 0; i < size; i++) {
                fin >> x;
                chunk.push_back(x);
                lungime++;
            }
            MPI_Ssend(&size, 1, MPI_INT, current,TAG_S, MPI_COMM_WORLD);
            MPI_Ssend(chunk.data(), size, MPI_DOUBLE, current,TAG_V, MPI_COMM_WORLD);
            current++;

        }
        vector<double>result(n);
        current = 0;
        for (int i = 1; i < p; i++) {
            MPI_Status status;
            vector<double>chunk_result(size);
            MPI_Recv(chunk_result.data(), size, MPI_DOUBLE, i, TAG_R_V, MPI_COMM_WORLD, &status);
            for (int j = 0; j < size; j++) {
                result[current + j] = chunk_result[j];
            }
            current+= size;
        }
        ofstream fout("output.txt");
        for (int i = 0; i < n; i++)fout << result[i]<<" ";
        cout << fixed << setprecision(2);
    }
    else {

        int size,A,B,C,D;
        MPI_Status status;
        MPI_Bcast(&A, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&B, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&C, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&D, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Recv(&size, 1, MPI_INT, 0, TAG_S, MPI_COMM_WORLD, &status);
        vector<double> sir_numere(size);
        int max = 0;
        MPI_Recv(sir_numere.data(), size, MPI_DOUBLE, 0, TAG_V, MPI_COMM_WORLD, &status);
        for (int i = 0; i < size; i++) {
            int x = sir_numere[i];
            sir_numere[i] = A * (B * x + C) + D;
            if (max < sir_numere[i])max = sir_numere[i];
        }
        MPI_Ssend(sir_numere.data(), size, MPI_DOUBLE, 0, TAG_R_V, MPI_COMM_WORLD);
        if (rank != p - 1) {
                MPI_Ssend(&max, 1, MPI_INT, p-1, TAG_MAX, MPI_COMM_WORLD);
            }
        else {
                int max_i;
                for (int i = 1; i < p - 1; i++) {
                    MPI_Recv(&max_i, 1, MPI_INT, i, TAG_MAX, MPI_COMM_WORLD, &status);
                    if (max < max_i)max = max_i;
                }
                cout << "Proces " << rank << " maxim " << max;
            }
    }
    MPI_Finalize();
    return 0;
}