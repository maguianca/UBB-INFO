#include <iostream>
#include <fstream>
#include <vector>
#include <mpi.h>
#include <cmath>

using namespace std;

#define X 2    
#define TAG_DATA 10
#define TAG_STOP 99

double eval_polinom(const vector<double>& coef, double val) {
    double rez = 0.0;
    double p_x = 1.0;
    for (size_t i = 0; i < coef.size(); i++) {
        rez += coef[i] * p_x;
        p_x *= val;
    }
    return rez;
}

void create_files() {
    ofstream fp("polinom.txt");
    fp << 3 << endl << 1 << endl << 2 << endl << 3 << endl << 4 << endl;
    fp.close();
    ofstream fi("input.txt");
    fi << 4 << endl << 1 << endl << 10 << endl << 100 << endl << 1000 << endl;
    fi.close();
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, p;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    int N;
    vector<double> coef;
    if (rank == 0) {
        create_files(); 
        ifstream fin("polinom.txt");
        fin >> N;
        coef.resize(N + 1);
        for (int i = 0; i <= N; i++) fin >> coef[i];
        fin.close();
    }

    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank != 0) coef.resize(N + 1);
    MPI_Bcast(coef.data(), N + 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        ifstream fin("input.txt");
        int n;
        fin >> n;
        vector<double> toate_val(n);
        for (int i = 0; i < n; i++) fin >> toate_val[i];
        fin.close();

        vector<int> destinatii; 
        vector<int> marimi; 
        vector<MPI_Request> reqs; 

        int current_idx = 0;
        int id_curent = 1;

        while (current_idx < n) {
            int count = (n - current_idx >= X) ? X : (n - current_idx);
            MPI_Request req;
            MPI_Isend(&toate_val[current_idx], count, MPI_DOUBLE, id_curent, TAG_DATA, MPI_COMM_WORLD, &req);
            reqs.push_back(req);
            destinatii.push_back(id_curent);
            marimi.push_back(count);

            current_idx += count;
            id_curent++;
            if (id_curent == p) id_curent = 1;
        }
        ofstream fout("output.txt");
        MPI_Status status;

        for (size_t i = 0; i < destinatii.size(); i++) {
            int worker = destinatii[i];
            int size = marimi[i];
            vector<double> rezultat_pachet(size);

            MPI_Recv(rezultat_pachet.data(), size, MPI_DOUBLE, worker, TAG_DATA, MPI_COMM_WORLD, &status);

            // Scriem in fisier
            for (int j = 0; j < size; j++) {
                fout << (long long)rezultat_pachet[j] << endl;
            }
        }
        fout.close();

        // Asteptam sa se curete Isend-urile
        MPI_Waitall(reqs.size(), reqs.data(), MPI_STATUSES_IGNORE);

        // Trimitem STOP la workeri
        for (int i = 1; i < p; i++) {
            double dummy = 0;
            MPI_Send(&dummy, 1, MPI_DOUBLE, i, TAG_STOP, MPI_COMM_WORLD);
        }

        cout << "Gata. Verifica output.txt" << endl;

    }
    else {
        // == WORKERI (Procesele > 0) ==
        while (true) {
            MPI_Status status;
            // Verificam ce vine
            MPI_Probe(0, MPI_ANY_TAG, MPI_COMM_WORLD, &status);

            if (status.MPI_TAG == TAG_STOP) {
                // Consumam mesajul si iesim
                double dummy;
                MPI_Recv(&dummy, 1, MPI_DOUBLE, 0, TAG_STOP, MPI_COMM_WORLD, &status);
                break;
            }

            // Aflam cat primim
            int count;
            MPI_Get_count(&status, MPI_DOUBLE, &count);
            vector<double> val(count);
            vector<double> rez(count);

            // Primim
            MPI_Recv(val.data(), count, MPI_DOUBLE, 0, TAG_DATA, MPI_COMM_WORLD, &status);

            // Calculam
            for (int i = 0; i < count; i++) {
                rez[i] = eval_polinom(coef, val[i]);
            }

            // Trimitem inapoi imediat
            MPI_Send(rez.data(), count, MPI_DOUBLE, 0, TAG_DATA, MPI_COMM_WORLD);
        }
    }

    MPI_Finalize();
    return 0;
}