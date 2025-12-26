#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>

using namespace std;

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

    if (rank == 0) {
        ifstream fin("input1.txt");
        int N;
        fin >> N;

        vector<double> vector_rezultat(N);
        vector<double> linie(N);

        MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
        vector<vector<double>> buffere_trimitere(N, vector<double>(N));
        vector<MPI_Request> send_reqs(N);
        vector<MPI_Request> recv_reqs(N);

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) fin >> buffere_trimitere[i][j];

            int dest = i % (p - 1) + 1;
            MPI_Isend(buffere_trimitere[i].data(), N, MPI_DOUBLE, dest, i, MPI_COMM_WORLD, &send_reqs[i]);

            MPI_Irecv(&vector_rezultat[i], 1, MPI_DOUBLE, dest, i, MPI_COMM_WORLD, &recv_reqs[i]);
        }
        fin.close();

        MPI_Waitall(N, recv_reqs.data(), MPI_STATUSES_IGNORE);
        MPI_Waitall(N, send_reqs.data(), MPI_STATUSES_IGNORE);


        ofstream fout("output.txt");
        for (int i = 0; i < N; i++) fout << vector_rezultat[i] << " ";
        fout.close();

        cout << "Calcul finalizat cu succes." << endl;

    }
    else {
        int N;
        MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

        int nr_linii_de_procesat = 0;
        for (int i = 0; i < N; i++) if (i % (p - 1) + 1 == rank) nr_linii_de_procesat++;

        vector<vector<double>> buffere_receptie_async(nr_linii_de_procesat, vector<double>(N));
        vector<double> sume_calculate(nr_linii_de_procesat);

        vector<MPI_Request> w_recv_reqs(nr_linii_de_procesat);
        vector<MPI_Request> w_send_reqs(nr_linii_de_procesat);
        vector<MPI_Status> w_statuses(nr_linii_de_procesat);

        int k = 0;
        for (int i = 0; i < N; i++) {
            if (i % (p - 1) + 1 == rank) {
                MPI_Irecv(buffere_receptie_async[k].data(), N, MPI_DOUBLE, 0, i, MPI_COMM_WORLD, &w_recv_reqs[k]);
                k++;
            }
        }

        MPI_Waitall(nr_linii_de_procesat, w_recv_reqs.data(), w_statuses.data());


        for (k = 0; k < nr_linii_de_procesat; k++) {
            sume_calculate[k] = accumulate(buffere_receptie_async[k].begin(), buffere_receptie_async[k].end(), 0.0);

            MPI_Isend(&sume_calculate[k], 1, MPI_DOUBLE, 0, w_statuses[k].MPI_TAG, MPI_COMM_WORLD, &w_send_reqs[k]);
        }

        MPI_Waitall(nr_linii_de_procesat, w_send_reqs.data(), MPI_STATUSES_IGNORE);
    }

    MPI_Finalize();
    return 0;
}