#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include<iomanip>
using namespace std;
#define TAG_V 3
#define TAG_X 4
#define TAG_R 5
#define X 2
#define TAG_R_V 6
#define TAG_R_C 7
#define NN 1000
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
    vector<double> vector_coeficienti;
    if (rank == 0) {
        ifstream fin("polinom.txt");
        int N;
        fin >> N;
        N = N + 1;
        vector_coeficienti.resize(N);
        for (int i = 0; i < N; i++)fin >> vector_coeficienti[i];
        fin.close();
    }
    double coeficient;
    MPI_Scatter(vector_coeficienti.data(), 1, MPI_DOUBLE, &coeficient, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    cout << "Rank " << rank << " coeficient primit " << coeficient << endl;
    int n;
    ifstream fin1("input.txt");
    if (rank == 0) {
        fin1 >> n;
    }
    double x;
    double v;
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    ofstream fout("output.txt");
    cout << "Rank " << rank << " n " << n<<endl;
    for (int i = 0; i < n; i++) {
        if (rank == 0) {
            fin1 >> x;
        }
        MPI_Bcast(&x, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        cout << "Rank " << rank << " aici " << n << " x "<<x<<endl;
        if (rank == 0) {
            v = coeficient;
            MPI_Ssend(&v, 1, MPI_DOUBLE, rank + 1, TAG_V, MPI_COMM_WORLD);
        }
        else {
            MPI_Recv(&v, 1, MPI_DOUBLE, rank - 1, TAG_V, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            v = v * x + coeficient;
            if (rank != p-1)
                MPI_Ssend(&v, 1, MPI_DOUBLE, rank + 1, TAG_V, MPI_COMM_WORLD);
            else {
                fout << fixed << setprecision(0);
                fout << v << " ";
                cout << "Rank " << rank << "v " << v << endl;
            }
        }
    }

    fin1.close();
    fout.close();
    
    cout << "Calcul finalizat cu succes." << endl;

    MPI_Finalize();
    return 0;
}