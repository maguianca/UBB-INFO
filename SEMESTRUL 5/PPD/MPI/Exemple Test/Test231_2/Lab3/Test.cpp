#include <iostream>
#include <fstream>
#include <mpi.h>
#include <cmath>

using namespace std;

#define MAX_SIZE 10000 
#define TAG_EXP  10  
#define TAG_VECT 20  
#define TAG_REZ  30  

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Status status; 

    if (size < 4 || size % 2 != 0) {
        if (rank == 0) cout << "Eroare: Trebuie numar par de procese >= 4." << endl;
        MPI_Finalize();
        return 0;
    }
    double local_data[MAX_SIZE];   
    double buffer_temp[MAX_SIZE];  

    int local_n = 0;    
    int my_exp = 0;    
    int neighbor_exp = 0;

    if (rank == 0) {
        ifstream f("inputA.txt");
        int n_total, a;
        f >> a >> n_total;
        my_exp = a;
        for (int i = 0; i < n_total; i++) f >> buffer_temp[i];
        f.close();

        int num_pairs = size / 2;
        local_n = n_total / num_pairs; 

        for (int i = 0; i < local_n; i++) local_data[i] = buffer_temp[i];

        for (int i = 1; i < num_pairs; i++) {
            int dest = 2 * i;
            MPI_Ssend(&a, 1, MPI_INT, dest, TAG_EXP, MPI_COMM_WORLD);
            MPI_Ssend(&buffer_temp[i * local_n], local_n, MPI_DOUBLE, dest, TAG_VECT, MPI_COMM_WORLD);
        }
    }
    else if (rank == 1) {
        ifstream f("inputB.txt");
        int n_total, b;
        f >> b >> n_total;
        my_exp = b;

        for (int i = 0; i < n_total; i++) f >> buffer_temp[i];
        f.close();

        int num_pairs = size / 2;
        local_n = n_total / num_pairs;

        for (int i = 0; i < local_n; i++) local_data[i] = buffer_temp[i];

        for (int i = 1; i < num_pairs; i++) {
            int dest = 2 * i + 1;
            MPI_Ssend(&b, 1, MPI_INT, dest, TAG_EXP, MPI_COMM_WORLD);
            MPI_Ssend(&buffer_temp[i * local_n], local_n, MPI_DOUBLE, dest, TAG_VECT, MPI_COMM_WORLD);
        }
    }
    else {
        int source_rank;
        if (rank % 2 == 0) source_rank = 0;
        else source_rank = 1;        

        MPI_Recv(&my_exp, 1, MPI_INT, source_rank, TAG_EXP, MPI_COMM_WORLD, &status);
        MPI_Recv(local_data, MAX_SIZE, MPI_DOUBLE, source_rank, TAG_VECT, MPI_COMM_WORLD, &status);
        MPI_Get_count(&status, MPI_DOUBLE, &local_n);
    }


    for (int i = 0; i < local_n; i++) {
        local_data[i] = pow(local_data[i], my_exp);
    }

    double partial_sum = 0.0;

    if (rank % 2 != 0) {
        int dest_partner = rank - 1;
        MPI_Ssend(local_data, local_n, MPI_DOUBLE, dest_partner, TAG_VECT, MPI_COMM_WORLD);
    }
    else {
        int source_partner = rank + 1;
        MPI_Recv(buffer_temp, MAX_SIZE, MPI_DOUBLE, source_partner, TAG_VECT, MPI_COMM_WORLD, &status);
        for (int i = 0; i < local_n; i++) {
            partial_sum += local_data[i] * buffer_temp[i];
        }
        if (rank != 0) {
            MPI_Ssend(&partial_sum, 1, MPI_DOUBLE, 0, TAG_REZ, MPI_COMM_WORLD);
        }
    }

    if (rank == 0) {
        double total_sum = partial_sum; 
        int num_pairs = size / 2;

        for (int i = 1; i < num_pairs; i++) {
            double recv_sum;
            int source = 2 * i;
            MPI_Recv(&recv_sum, 1, MPI_DOUBLE, source, TAG_REZ, MPI_COMM_WORLD, &status);
            total_sum += recv_sum;
        }

        cout << "Suma totala S = " << total_sum << endl;
    }

    MPI_Finalize();
    return 0;
}