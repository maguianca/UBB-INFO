#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include <iomanip>
#include <map>
#include <algorithm>
#include <cmath>
#include<iomanip>
using namespace std;
#define TAG_MAX 3     
#define TAG_V 4      
#define TAG_X 5     
#define TAG_R_V 6     
#define TAG_R_C 7     
#define TAG_R_CC 8    
#define TAG_N 9   
void generare_input_perechi() {
    ofstream f("input1.txt");
    int n = 10000*2;
    f << n << endl;
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        double val1 = ((double)rand() / RAND_MAX) * 2.0;
        double val2 = ((double)rand() / RAND_MAX) * 2.0;
        f << val1 << " " << val2 << endl;
    }
    f.close();
    cout << "Generat input.txt cu 10.000 de perechi in [0, 2]" << endl;
}
double F(double x, vector<double>coef) {
    double A, B, C, D;
    A = coef[0];
    B = coef[1];
    C = coef[2];
    D = coef[3];
    return A * (B * x + C) + D;
}
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, p;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    generare_input_perechi();
    if (p < 2) {
        if (rank == 0) cout << "Eroare: Sunt necesare cel putin 2 procese." << endl;
        MPI_Finalize();
        return 0;
    }

    const int num_workers = p - 1;

    if (rank == 0) {
        ifstream fin("functie.txt");
        int coef;
        fin >> coef;
        vector<double>coeficienti(coef);
        for (int i = 0; i < coef; i++) {
            fin >> coeficienti[i];
        }
        MPI_Bcast(&coef, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(coeficienti.data(), coef, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        fin.close();
        ifstream fin1("input.txt");
        int n;
        fin1 >> n;
        int local = n / num_workers;
        vector<double>chunk(local);
        int id = 1;
        int current = 0;
        while (current < n) {
            for (int i = 0; i < local; i++) {
                fin1 >> chunk[i];
            }
            MPI_Ssend(chunk.data(), local, MPI_DOUBLE, id,TAG_V, MPI_COMM_WORLD);
            id++;
            current += local;
        }
        id = 1;
        fin1.close();
        ofstream fout("output.txt");
        while (id < p) {
            //cout << "rank " << rank << " local " << local << endl;
            MPI_Recv(chunk.data(), local, MPI_DOUBLE, id, TAG_R_V, MPI_COMM_WORLD,MPI_STATUS_IGNORE);
            for (int i = 0; i < local; i++) {
                fout << chunk[i] << " ";
            }
            id++;
        }
        cout << "calcul finalizat" << endl;
    }
    else {
        int coef;
        vector<double>coeficienti;
        MPI_Bcast(&coef, 1, MPI_INT, 0, MPI_COMM_WORLD);
        coeficienti.resize(coef);
        MPI_Bcast(coeficienti.data(), coef, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        int n;
        MPI_Status status;
        MPI_Probe(0, TAG_V,MPI_COMM_WORLD, &status);
        MPI_Get_count(&status, MPI_DOUBLE, &n);
        vector<double>result(n);
        MPI_Recv(result.data(), n, MPI_DOUBLE, 0,TAG_V, MPI_COMM_WORLD, &status);
        double max = -100;
        for (int i = 0; i < n; i++) {
            result[i] = F(result[i], coeficienti);
            if (max < result[i])max= result[i];
        }
        //cout << "rank " << rank << " n " << n<<endl;
        MPI_Ssend(result.data(), n, MPI_DOUBLE, 0, TAG_R_V, MPI_COMM_WORLD);
        if (rank != p-1) {
            MPI_Ssend(&max, 1, MPI_DOUBLE, p-1, TAG_MAX, MPI_COMM_WORLD);
        }
        else {
            double max_loc;
            for (int i = 1; i < p-1; i++) {
                MPI_Recv(&max_loc, 1, MPI_DOUBLE, i,TAG_MAX, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                if (max < max_loc)max = max_loc;
            }
            cout << "MAXIM GLOBAL " << max << endl;

        }
    }

    MPI_Finalize();
    return 0;
}

