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
#define TAG_T 4      
#define TAG_R_S 5     
#define TAG_R_C 6     
#define TAG_R_T 7     

int main3(int argc, char** argv) {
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
        ifstream fin("input.txt");
        int n_total;
        if (!(fin >> n_total)) n_total = 0;

        vector<int> cartiere_intrare(n_total);
        vector<double> temperaturi_intrare(n_total);
        for (int i = 0; i < n_total; i++) fin >> cartiere_intrare[i] >> temperaturi_intrare[i];
        fin.close();
        int count_base = n_total / num_workers;
        int remainder = n_total % num_workers;
        int current_offset = 0;
        double total_temp_sum = 0.0;
        map<int, double> global_sum_temp;
        map<int, int> global_count_temp;

        for (int i = 1; i < p; i++) {

            int count_to_send = count_base + (i <= remainder ? 1 : 0);
            MPI_Ssend(&count_to_send, 1, MPI_INT, i, TAG_R_C, MPI_COMM_WORLD);
            MPI_Ssend(&cartiere_intrare[current_offset], count_to_send, MPI_INT, i, TAG_C, MPI_COMM_WORLD);
            MPI_Ssend(&temperaturi_intrare[current_offset], count_to_send, MPI_DOUBLE, i, TAG_T, MPI_COMM_WORLD);

            current_offset += count_to_send;
        }
        for (int i = 1; i < p; i++) {
            MPI_Status status;
            int count_unique_cartiere;
            double worker_local_sum;
            MPI_Recv(&worker_local_sum, 1, MPI_DOUBLE, i, TAG_R_S, MPI_COMM_WORLD, &status);
            total_temp_sum += worker_local_sum;
            MPI_Recv(&count_unique_cartiere, 1, MPI_INT, i, TAG_R_C, MPI_COMM_WORLD, &status);

            vector<int> received_cartiere(count_unique_cartiere);
            vector<double> received_sums(count_unique_cartiere);
            vector<int> received_counts(count_unique_cartiere);
            MPI_Recv(received_cartiere.data(), count_unique_cartiere, MPI_INT, i, TAG_C, MPI_COMM_WORLD, &status);
            MPI_Recv(received_sums.data(), count_unique_cartiere, MPI_DOUBLE, i, TAG_T, MPI_COMM_WORLD, &status);
            MPI_Recv(received_counts.data(), count_unique_cartiere, MPI_INT, i, TAG_R_T, MPI_COMM_WORLD, &status);
            for (int j = 0; j < count_unique_cartiere; j++) {
                global_sum_temp[received_cartiere[j]] += received_sums[j];
                global_count_temp[received_cartiere[j]] += received_counts[j];
            }
        }
        double oras_average = total_temp_sum / n_total;

        cout << fixed << setprecision(2);
        cout << "Temperatura medie pentru intregul oras: " << oras_average << endl;

        for (const auto& pair : global_sum_temp) {
            int nei_id = pair.first;
            double final_sum = pair.second;
            int final_count = global_count_temp[nei_id];
            cout << "Cartier " << nei_id << " temperatura medie: " << final_sum / final_count << endl;
        }
    }
    else {

        int local_n;
        MPI_Status status;
        MPI_Recv(&local_n, 1, MPI_INT, 0, TAG_R_C, MPI_COMM_WORLD, &status);
        vector<int> cartier(local_n);
        vector<double> temperatura(local_n);

        MPI_Recv(cartier.data(), local_n, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        MPI_Recv(temperatura.data(), local_n, MPI_DOUBLE, 0, TAG_T, MPI_COMM_WORLD, &status);
        double local_total_sum = 0.0;
        map<int, double> local_sum_temp;
        map<int, int> local_count_temp;

        for (int i = 0; i < local_n; i++) {
            int cartier_numar = cartier[i];
            double temp_val = temperatura[i];

            local_total_sum += temp_val;
            local_sum_temp[cartier_numar] += temp_val;
            local_count_temp[cartier_numar] += 1;
        }
        int unique_cartiere = local_sum_temp.size();

        vector<int> result_cartiere;
        vector<double> result_sums;
        vector<int> result_counts;

        for (const auto& pair : local_sum_temp) {
            int nei_id = pair.first;
            result_cartiere.push_back(nei_id);
            result_sums.push_back(pair.second); 
            result_counts.push_back(local_count_temp[nei_id]); 
        }
        MPI_Ssend(&local_total_sum, 1, MPI_DOUBLE, 0, TAG_R_S, MPI_COMM_WORLD);
        MPI_Ssend(&unique_cartiere, 1, MPI_INT, 0, TAG_R_C, MPI_COMM_WORLD);
        MPI_Ssend(result_cartiere.data(), unique_cartiere, MPI_INT, 0, TAG_C, MPI_COMM_WORLD);
        MPI_Ssend(result_sums.data(), unique_cartiere, MPI_DOUBLE, 0, TAG_T, MPI_COMM_WORLD);
        MPI_Ssend(result_counts.data(), unique_cartiere, MPI_INT, 0, TAG_R_T, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}