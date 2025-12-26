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
int f(int numar, int x) {
    int y = numar;
    int suma = 0;
    while (y > 0) {
        suma += y % 10;
        y = y / 10;
    }
    if (suma >= x) {
        return numar / 2;
    }
    return numar * 2;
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
        vector<int>numbers(n);
        for (int i = 0; i < n; i++)
            fin >> numbers[i];
        cout << "introduceti x: ";
        cin >> x;
        int A = 0, B = 0;
        MPI_Bcast(&x, 1, MPI_INT, 0, MPI_COMM_WORLD);
        vector<int>numere_pare;
        vector<int>numere_impare;
        for (int i = 0; i < n; i++) {
            if (i % 2 == 0)numere_pare.push_back(numbers[i]);
            else numere_impare.push_back(numbers[i]);
        }
        int n_par = numere_pare.size();
        int n_impar = numere_impare.size();
        const int nr_impare = (num_workers + 1) / 2;
        const int nr_pare = num_workers / 2;
        int count_base_impar = n_impar / nr_impare;
        int remainder_impar = n_impar % nr_impare;
        int count_base_par = n_par / nr_pare;
        int remainder_par = n_par % nr_pare;
        int current_offset_impar = 0;
        int current_offset_par = 0;
        int rank_impar_counter = 0; 
        int rank_par_counter = 0;
        for (int i = 1; i <= num_workers; i++) {
            int count_to_send;
            if (i % 2 == 1) {
                rank_impar_counter++;
                count_to_send = count_base_impar+ (i <= remainder_impar ? 1 : 0);
                MPI_Ssend(&count_to_send, 1, MPI_INT, i, TAG_C, MPI_COMM_WORLD);
                MPI_Ssend(numere_impare.data()+current_offset_impar, count_to_send, MPI_INT, i, TAG_V, MPI_COMM_WORLD);
                current_offset_impar += count_to_send;
            }
            else {
                rank_par_counter++;
                count_to_send = count_base_par + (i <= remainder_par ? 1 : 0);
                MPI_Ssend(&count_to_send, 1, MPI_INT, i, TAG_C, MPI_COMM_WORLD);
                MPI_Ssend(numere_pare.data() + current_offset_par, count_to_send, MPI_INT, i, TAG_V, MPI_COMM_WORLD);
                current_offset_par += count_to_send;
            }
         
        }
        vector<int>result_impare(n_impar);
        vector<int>result_pare(n_par);
        current_offset_par = 0;
        current_offset_impar = 0;
        for (int i = 1; i <=num_workers; i++) {
            MPI_Status status;
            int A_temp, B_temp;
            int local_n;
            MPI_Recv(&local_n, 1, MPI_INT, i, TAG_N, MPI_COMM_WORLD,&status);
            vector<int> received_numbers(local_n);
            MPI_Recv(&A_temp, 1, MPI_INT, i, TAG_R_A, MPI_COMM_WORLD, &status);
            MPI_Recv(&B_temp, 1, MPI_INT, i, TAG_R_B, MPI_COMM_WORLD, &status);
            A += A_temp;
            B += B_temp;
            if (i % 2 == 1) {
                MPI_Recv(result_impare.data() + current_offset_impar, local_n, MPI_INT, i, TAG_R_V, MPI_COMM_WORLD,&status);
                current_offset_impar += local_n;
            }
            else {
                MPI_Recv(result_pare.data() + current_offset_par, local_n, MPI_INT, i, TAG_R_V, MPI_COMM_WORLD,&status);
                current_offset_par += local_n;
            }
        }
        vector<int>result(n);
        int odd_idx = 0;
        int even_idx = 0;
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) { 
                result[i] = result_pare[even_idx++];
            }
            else { 
                result[i] = result_impare[odd_idx++];
            }
        }
        ofstream fout("result.txt");
        for (int i = 0; i < n; i++)fout << result[i]<<" ";
        cout << fixed << setprecision(2);
        cout << "A: " << A <<"\nB: " << B;
        
    }
    else {

        int local_n,xx;
        MPI_Status status;
        MPI_Bcast(&xx, 1, MPI_INT, 0, MPI_COMM_WORLD);
        //cout << "xx: " << xx<<endl;
        MPI_Recv(&local_n, 1, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        vector<int> sir_numere(local_n);
        int A = 0, B = 0;
        MPI_Recv(sir_numere.data(), local_n, MPI_INT, 0, TAG_V, MPI_COMM_WORLD, &status);
        for (int i = 0; i < local_n; i++) {
            int x = f(sir_numere[i],xx);
            if (sir_numere[i] == x/2) {
                B++;
            }
            else {
                A++;
            }
            sir_numere[i] = x;
        }
        MPI_Ssend(&local_n, 1, MPI_INT, 0, TAG_N, MPI_COMM_WORLD);
        MPI_Ssend(&A, 1, MPI_INT, 0, TAG_R_A, MPI_COMM_WORLD);
        MPI_Ssend(&B, 1, MPI_INT, 0, TAG_R_B, MPI_COMM_WORLD);
        MPI_Ssend(sir_numere.data(), local_n, MPI_INT, 0, TAG_R_V, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}