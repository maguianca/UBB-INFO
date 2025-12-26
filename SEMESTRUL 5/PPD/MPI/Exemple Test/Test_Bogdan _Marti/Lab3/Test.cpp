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
#define TAG_C 3     
#define TAG_V 4      
#define TAG_X 5     
#define TAG_R_V 6     
#define TAG_R_A 7     
#define TAG_R_B 8    
#define TAG_N 9     
#define TAG_SUM1 10
#define TAG_SUM2 11
int h(int numar, int x) {
    if (numar < x) {
        return numar + x;
    }
    return numar / 2;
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
        ifstream fin("numbers.txt");
        int n,x;
        if (!(fin >> n)) n = 0;
        int num_workers = p - 1;
        int count_base = n / num_workers;
        int remainder = n % num_workers;
        vector<int>numbers(n);
        for (int i = 0; i < n; i++)
            fin >> numbers[i];
        int current_offset = 0;
        cout << "introduceti x: ";
        cin >> x;
        MPI_Bcast(&x, 1, MPI_INT, 0, MPI_COMM_WORLD);
        for (int i = 1; i <= num_workers; i++) {
            int count_to_send = count_base + (i <= remainder ? 1 : 0);
            MPI_Ssend(&count_to_send, 1, MPI_INT, i, TAG_C, MPI_COMM_WORLD);
            MPI_Ssend(&numbers[current_offset], count_to_send, MPI_INT, i, TAG_V, MPI_COMM_WORLD);
            current_offset += count_to_send;
        }
        vector<int>result_numere(n);
        MPI_Status status;
        int current = 0;
        for (int i = 1; i <=num_workers; i++) {
            int local_n;
            MPI_Recv(&local_n, 1, MPI_INT, i, TAG_N, MPI_COMM_WORLD,&status);
            vector<int> received_numbers(local_n);
            MPI_Recv(received_numbers.data(), local_n, MPI_INT, i, TAG_R_V, MPI_COMM_WORLD, &status);
            for (int j = 0; j < local_n; j++) {
                result_numere[current + j] = received_numbers[j];
            }
            current+= local_n;
        }
        int suma_t = 0;
        MPI_Ssend(&suma_t, 1, MPI_INT, 1, TAG_SUM2, MPI_COMM_WORLD);
        ofstream fout("result.txt");
        for (int i = 0; i < n; i++)fout << result_numere[i]<<" ";
        MPI_Recv(&suma_t, 1, MPI_INT, num_workers, TAG_SUM2, MPI_COMM_WORLD, &status);
        cout << fixed << setprecision(2);
        cout << "Suma initiala " << suma_t;
        
    }
    else {

        int local_n,xx;
        MPI_Status status;
        MPI_Bcast(&xx, 1, MPI_INT, 0, MPI_COMM_WORLD);
        cout << "xx: " << xx<<endl;
        MPI_Recv(&local_n, 1, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        vector<int> sir_numere(local_n);
        int suma = 0,suma_r;
        MPI_Recv(sir_numere.data(), local_n, MPI_INT, 0, TAG_V, MPI_COMM_WORLD, &status);
        for (int i = 0; i < local_n; i++) {
            suma += sir_numere[i];
            int x = h(sir_numere[i],xx);
            sir_numere[i] = x;
        }
        MPI_Ssend(&local_n, 1, MPI_INT, 0, TAG_N, MPI_COMM_WORLD);
        MPI_Ssend(sir_numere.data(), local_n, MPI_INT, 0, TAG_R_V, MPI_COMM_WORLD);
        MPI_Recv(&suma_r, 1, MPI_INT, rank - 1, TAG_SUM2, MPI_COMM_WORLD,&status);
        suma_r += suma;
        if (rank != num_workers) {
            MPI_Ssend(&suma_r, 1, MPI_INT, rank + 1, TAG_SUM2, MPI_COMM_WORLD);
        }
        else {
            MPI_Ssend(&suma_r, 1, MPI_INT, 0, TAG_SUM2, MPI_COMM_WORLD);
        }


    }

    MPI_Finalize();
    return 0;
}