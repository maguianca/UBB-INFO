#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include <cstdlib> 
#include <ctime>   
using namespace std;
void genereaza_input() {
    ofstream fout("input.txt");
    double a = 200.0;
    int n = 1000;
    fout << a << endl;
    fout << n << endl;
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        int valoare = rand() % 100;
        fout << valoare << endl;
    }

    fout.close();
    cout << "Fisierul input.txt a fost generat (a=" << a << ", n=" << n << ")." << endl;
}
double f(double a, int x) {
    return x * x * x * a - x * x * a * a - a;
}
#define TAG_C 3
#define TAG_V 4
#define TAG_R_C 5
#define TAG_R_V 6
#define TAG_N 7
#define TAG_R_N 8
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
    genereaza_input();
    if (rank == 0) {
        ifstream fin("input.txt");
        int a,n;
        fin >> a>>n;
        MPI_Bcast(&a, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        vector<int>numere(n);
        for (int i = 0; i < n; i++)fin >> numere[i];
        fin.close();
        int count_base = n / p;
        int remainder = n % p;
        int rec_n = count_base + (0 < remainder ? 1 : 0);
        int current_offset = rec_n;
        for (int i = 1; i < p; i++) {
            int count_to_send = count_base + (i< remainder ? 1 : 0);
            MPI_Ssend(&count_to_send, 1, MPI_INT, i, TAG_C, MPI_COMM_WORLD);
            MPI_Ssend(&numere[current_offset], count_to_send, MPI_INT, i, TAG_V, MPI_COMM_WORLD);
            current_offset += count_to_send;
        }
        MPI_Status status;
        //int rec_n= count_base + (0 < remainder ? 1 : 0);
        //MPI_Recv(&rec_n, 1, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        vector<int>segment(rec_n);
        //MPI_Recv(&segment, rec_n, MPI_INT, 0, TAG_V, MPI_COMM_WORLD, &status);
        int neg = 0;
        for (int i = 0; i < rec_n; i++) {
            segment[i] = f(a, numere[i]);
            if (segment[i] < 0)neg++;
        }
        MPI_Ssend(&neg, 1, MPI_INT, 1, TAG_N, MPI_COMM_WORLD);
        ofstream fout("output.txt");
        for (int i = 0; i < rec_n; i++)fout << segment[i] << " ";
        cout << "am trecut" << endl;
        for (int i = 1; i < p; i++) {
            MPI_Recv(&rec_n, 1, MPI_INT, i, TAG_R_C, MPI_COMM_WORLD,&status);
            MPI_Recv(segment.data(), rec_n, MPI_INT, i, TAG_R_V, MPI_COMM_WORLD, &status);
            for (int j = 0; j < rec_n; j++)fout << segment[j] << " ";
        }
        cout << "aici" << endl;
        MPI_Recv(&neg, 1, MPI_INT, 1, TAG_R_N, MPI_COMM_WORLD,&status);
        fout << "\n  Numar de valori negative = " << neg;
        fout.close();
        cout << "Calcul finalizat cu succes." << endl;

    }
    else {
        int a;
        MPI_Bcast(&a, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        MPI_Status status;
        int rec_n;
        MPI_Recv(&rec_n, 1, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        vector<int>segment(rec_n);
        MPI_Recv(segment.data(), rec_n, MPI_INT, 0, TAG_V, MPI_COMM_WORLD, &status);
        int neg = 0;
        for (int i = 0; i < rec_n; i++) {
            segment[i] = f(a, segment[i]);
            if (segment[i] < 0)neg++;
        }
        if (rank != 1) {
            MPI_Ssend(&neg, 1, MPI_INT, 1, TAG_N, MPI_COMM_WORLD);
            cout << "trimit neg" << endl;
        }
        else {
            int neg_i;
            for (int i = 0; i < p; i++) {
                if (i == 1)continue;
                MPI_Recv(&neg_i, 1, MPI_INT, i,TAG_N, MPI_COMM_WORLD, &status);
                neg += neg_i;
            }
            cout << "neg in proces 1 este " << neg_i << endl;
        }
        MPI_Ssend(&rec_n, 1, MPI_INT,0, TAG_R_C, MPI_COMM_WORLD);
        MPI_Ssend(segment.data(), rec_n, MPI_INT, 0, TAG_R_V, MPI_COMM_WORLD);
        if(rank==1) MPI_Ssend(&neg, 1, MPI_INT, 0, TAG_R_N, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}