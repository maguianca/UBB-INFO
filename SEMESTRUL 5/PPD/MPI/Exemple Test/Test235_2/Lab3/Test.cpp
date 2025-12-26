#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include<iomanip>
using namespace std;
#define TAG_V 3
#define TAG_C 4
#define TAG_R 5
#define X 2
#define TAG_R_V 6
#define TAG_R_C 7
#define NN 1000
double eval_polinom(const vector<double>& coef, double x) {
    double result = 0.0;
    for (int i = 0; i < coef.size(); i++) {
        result = result * x + coef[i];
    }
    return result;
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

    if (rank == 0) {
        ifstream fin("polinom.txt");
        int N;
        fin >> N;
        N = N + 1;
        vector<double> vector_coeficienti(N);
        for (int i = 0; i < N; i++)fin >> vector_coeficienti[i];
        fin.close();
        MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(vector_coeficienti.data(), N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

        ifstream fin1("input.txt");
        int n;
        fin1 >> n;

        vector<MPI_Request> send_reqs;
        vector<MPI_Request> recv_reqs;
        vector<vector<double>> valori_buffers;
        vector<double> result(n);
        int base_load = n / (p-1);
        int extra = n % (p-1);
        int current = 0;
        int id = 1;

        while (current < n && id < p) {
            int length = base_load + (id <= extra ? 1 : 0);
            vector<double> valori_s(length);
            for (int i = 0; i < length; i++) {
                fin1 >> valori_s[i];
            }
            valori_buffers.push_back(valori_s);
            MPI_Ssend(&length, 1, MPI_INT, id, TAG_C, MPI_COMM_WORLD);

            MPI_Request send_req;
            MPI_Isend(valori_buffers.back().data(), length, MPI_DOUBLE, id, TAG_V,
                MPI_COMM_WORLD, &send_req);
            send_reqs.push_back(send_req);

            MPI_Request recv_req;
            MPI_Irecv(&result[current], length, MPI_DOUBLE, id, TAG_R_V,
                MPI_COMM_WORLD, &recv_req);
            recv_reqs.push_back(recv_req);

            id++;
            current += length;
        }
        MPI_Waitall(send_reqs.size(), send_reqs.data(), MPI_STATUSES_IGNORE);
        MPI_Waitall(recv_reqs.size(), recv_reqs.data(), MPI_STATUSES_IGNORE);

        fin1.close();
        ofstream fout("output.txt");
        fout << fixed << setprecision(0);
        for (int i = 0; i < n; i++) {
            fout << result[i] << " ";
        }
        fout.close();
    
        cout << "Calcul finalizat cu succes." << endl;
    }
    else {
        int N;
        MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
        vector<double> vector_coeficienti(N);
        MPI_Bcast(vector_coeficienti.data(), N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        MPI_Request request1,request2;
        MPI_Status status;
        int length;
        MPI_Recv(&length, 1, MPI_INT, 0, TAG_C, MPI_COMM_WORLD,&status);
        vector<double> segment(length);
        MPI_Irecv(segment.data(), length, MPI_DOUBLE, 0, TAG_V, MPI_COMM_WORLD, &request2);
        MPI_Wait(&request2, &status);
        for (int i = 0; i < length; i++) {
            segment[i] = eval_polinom(vector_coeficienti, segment[i]);
        }
        MPI_Isend(segment.data(), length, MPI_DOUBLE, 0, TAG_R_V, MPI_COMM_WORLD, &request1);
        MPI_Wait(&request1, &status);
        cout << "rank " << rank<<endl;
    }

    MPI_Finalize();
    return 0;
}