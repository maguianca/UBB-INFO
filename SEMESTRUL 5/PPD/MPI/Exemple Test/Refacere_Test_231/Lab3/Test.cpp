#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include<iomanip>
using namespace std;
#define TAG_V 3
#define TAG_R_V 4
#define TAG_RESULT 5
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
        ifstream fin("input.txt");
        int n;
        fin >> n;
        MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
        vector<vector<int>>numere_matrice;
        vector<MPI_Request>requests;
        vector<MPI_Request>recvs;
        vector<int>result(n);
        int current = 0;
        for (int i = 0; i < n; i++) {
            MPI_Request req,recv;
            vector<int>partial(n);
            for (int j = 0; j < n; j++)fin >> partial[j];
            numere_matrice.push_back(partial);
            int dest = i % (p - 1) + 1;
            MPI_Isend(numere_matrice.back().data(), n, MPI_INT, dest, TAG_V, MPI_COMM_WORLD, &req);
            requests.push_back(req);
            MPI_Irecv(&result[i], 1, MPI_INT, dest, TAG_R_V, MPI_COMM_WORLD, &recv);
            recvs.push_back(recv);
        }
        MPI_Waitall(n, requests.data(), MPI_STATUSES_IGNORE);
        MPI_Waitall(n, recvs.data(), MPI_STATUSES_IGNORE);
        fin.close();
        ofstream fout("output.txt");
        for (int i = 0; i < n; i++)fout << result[i] << " ";
        cout << "Calcul finalizat cu succes." << endl;
        
    }
    else {
        int n,nr_linii=0;
        MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
        for (int i = 0; i < n; i++) {
            if ((i % (p - 1) + 1)== rank)nr_linii++;
        }
        MPI_Status status;
        //MPI_Probe(0, TAG_V,MPI_COMM_WORLD,&status);
        //MPI_Get_count(&status, MPI_INT, &n);
        vector<int>result(n);
        MPI_Request req;
        vector<MPI_Request>recv_vector;
        vector<int>suma(nr_linii);
        for (int i = 0; i < nr_linii; i++) {
            MPI_Irecv(result.data(), n, MPI_INT, 0, TAG_V, MPI_COMM_WORLD, &req);
            MPI_Wait(&req, &status);
            int sum = 0;
            for (int j = 0; j < n;j++)sum += result[j];
            suma[i] = sum;
            MPI_Isend(&suma[i], 1, MPI_INT, 0, TAG_R_V, MPI_COMM_WORLD, &req);
            recv_vector.push_back(req);
        }
        MPI_Waitall(nr_linii,recv_vector.data(),MPI_STATUSES_IGNORE);
    }

    MPI_Finalize();
    return 0;
}