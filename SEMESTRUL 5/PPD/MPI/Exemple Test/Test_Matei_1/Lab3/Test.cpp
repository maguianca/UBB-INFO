#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include<iomanip>
#include<map>
using namespace std;
#define TAG_C 3
#define TAG_T 4
#define TAG_R_S 5
#define TAG_R_C 6
#define TAG_R_T 7
#define MAX_N 1000
int main0(int argc, char** argv) {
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
        cout << fixed << setprecision(3);
        int n;
        fin>> n;
        int nr_cartiere = 0;
        p = p - 1;
        int local = n / p;
        int remaining = n%p;
        for (int i = 1; i <=p; i++) {
            int trimitere = local + (i <= remaining ? 1 : 0);
            vector<int>nr_cartier(MAX_N);
            vector<double>temperatura(MAX_N);
            for (int i = 0; i < trimitere; i++) {
                fin >> nr_cartier[i] >> temperatura[i];
            }
            MPI_Ssend(nr_cartier.data(), trimitere, MPI_INT, i, TAG_C, MPI_COMM_WORLD);
            MPI_Ssend(temperatura.data(), trimitere, MPI_DOUBLE, i, TAG_T, MPI_COMM_WORLD);
        }
        fin.close();
        double temp_suma=0.0;
        map<int, int>numar_cart;
        map<int, double>temp_cart;
        int n_primit;
        for (int i = 1; i <= p; i++) {
            vector<int>t_cart(MAX_N);
            vector<double>t_temp(MAX_N);
            double suma_temp;
            MPI_Status status;
            MPI_Recv(&suma_temp, 1, MPI_DOUBLE,i,TAG_R_S, MPI_COMM_WORLD,&status);
            MPI_Recv(t_cart.data(), MAX_N, MPI_INT, i, TAG_R_C, MPI_COMM_WORLD, &status);
            MPI_Recv(t_temp.data(), MAX_N, MPI_DOUBLE, i, TAG_R_T, MPI_COMM_WORLD, &status);
            MPI_Get_count(&status, MPI_INT, &n_primit);
            temp_suma += suma_temp;
            for (int i = 0; i < n_primit; i++) {
                int temp = t_temp[i];
                int cart = t_cart[i];
                if (numar_cart.find(cart) == numar_cart.end()) {
                    numar_cart[cart] = 1;
                    temp_cart[cart] = temp;
                }
                else {
                    numar_cart[cart] += 1;
                    temp_cart[cart] += temp;

                }
            }
        }
        cout << "Suma " << temp_suma << endl;
        temp_suma = temp_suma /(double) n;
        cout << "Temperatura medie " << temp_suma << endl;
        for (const auto& pair : numar_cart) {
            int nei_id = pair.first;
            double total_nr = pair.second;
            cout << "cartier " << nei_id << " temperatura " << double(temp_cart[nei_id] /(double) total_nr) << endl;

        }

    }
    else {
        vector<int>cartier(MAX_N);
        vector<double>temperatura(MAX_N);
        int local;
        MPI_Status status;
        MPI_Recv(cartier.data(), MAX_N, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        MPI_Recv(temperatura.data(), MAX_N, MPI_DOUBLE, 0, TAG_T, MPI_COMM_WORLD, &status);
        MPI_Get_count(&status, MPI_INT, &local);
        double suma = 0.0;
        map<int, double>calcul_temp;
        map<int, int>numar;
        for (int i = 0; i < local; i++) {
            int cartier_numar = cartier[i];
            if (calcul_temp.find(cartier_numar) == calcul_temp.end()) {
                calcul_temp[cartier_numar] = temperatura[i];
                numar[cartier_numar] = 1;
            }
            else {
                calcul_temp[cartier_numar] += temperatura[i];
                numar[cartier_numar] += 1;
            }
            suma += temperatura[i];
        }
        vector<int>result_cartier;
        vector<double>result_temperatura;
        for (const auto& pair : numar) {
            int nei_id = pair.first;
            double total_nr = pair.second;
            result_cartier.push_back(nei_id);
            result_temperatura.push_back(calcul_temp[nei_id]);
            
        }
        MPI_Ssend(&suma, 1, MPI_DOUBLE, 0, TAG_R_S, MPI_COMM_WORLD);
        MPI_Ssend(result_cartier.data(),local,MPI_INT, 0, TAG_R_C, MPI_COMM_WORLD);
        MPI_Ssend(result_temperatura.data(),local, MPI_DOUBLE, 0, TAG_R_T, MPI_COMM_WORLD);

    }

    MPI_Finalize();
    return 0;
}