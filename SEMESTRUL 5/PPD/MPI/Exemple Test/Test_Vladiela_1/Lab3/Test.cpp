#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include<iomanip>
using namespace std;
#define TAG_VECT 3
#define TAG_COEF 4
#define TAG_RESULT 5
double eval_polinom(const vector<double>& coef, double x) {
    double result = 0.0;
    for (int i = 0; i <= coef.size()-1; i++) {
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

        vector<double> linie(N);
        MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(vector_coeficienti.data(), N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        
        
        ifstream fin1("input.txt");
        int n;
        fin1 >> n;
        int local = n / p;

        vector<double>local_buf(n);
        vector<double>buf_temp(n);

        for (int i = 0; i < n; i++)fin1 >> buf_temp[i];
        fin1.close();
        for (int i = 0; i < local; i++)local_buf[i] = buf_temp[i];

        for (int i = 1; i < p; i++) {
            MPI_Ssend(&local, 1, MPI_INT, i, TAG_COEF, MPI_COMM_WORLD);
            MPI_Ssend(&buf_temp[i * local], local, MPI_DOUBLE, i, TAG_VECT, MPI_COMM_WORLD);
        }
        ofstream fout("output.txt");
        fout << fixed << setprecision(0);

        for (int i = 0; i < local; i++) {
            local_buf[i] = eval_polinom(vector_coeficienti, local_buf[i]);
            fout << local_buf[i] << " ";
        }
        vector<double>result(n);
        for (int i = 1; i < p; i++) {
            MPI_Recv(result.data(), local, MPI_DOUBLE, i, TAG_RESULT, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            for (int i = 0; i < local; i++)
                fout << result[i] << " ";
        }
        /*
        vector<double> final_result(n_total);
        for (int i = 0; i < local_n; i++) {
            final_result[i] = eval_polinom(vector_coeficienti, buf_temp[i]); 
        }
        for (int i = 1; i < p; i++) {
            int offset = i * local_n;
            MPI_Recv(&final_result[offset], local_n, MPI_DOUBLE, i, TAG_RESULT, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        ofstream fout("output.txt");
        for (double val : final_result) {
            fout << val << " ";
        }*/
        fout.close();

        cout << "Calcul finalizat cu succes." << endl;

    }
    else {
        int N;
        MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
        vector<double> vector_coeficienti(N);
        MPI_Bcast(vector_coeficienti.data(), N, MPI_DOUBLE, 0, MPI_COMM_WORLD);


        int nr_linii_de_procesat = 0;
        for (int i = 0; i < N; i++) if (i % (p - 1) + 1 == rank) nr_linii_de_procesat++;
        int n;
        MPI_Status status;
        MPI_Recv(&n, 1, MPI_INT, 0, TAG_COEF, MPI_COMM_WORLD, &status);
        vector<double>local_data(n);
        MPI_Recv(local_data.data(), n, MPI_DOUBLE, 0, TAG_VECT, MPI_COMM_WORLD, &status);
        int local_n;
        MPI_Get_count(&status, MPI_DOUBLE, &local_n);
        for (int i = 0; i < local_n; i++) {
            local_data[i] = eval_polinom(vector_coeficienti, local_data[i]);
        }
        MPI_Ssend(local_data.data(), local_n, MPI_DOUBLE, 0, TAG_RESULT, MPI_COMM_WORLD);

    }

    MPI_Finalize();
    return 0;
}