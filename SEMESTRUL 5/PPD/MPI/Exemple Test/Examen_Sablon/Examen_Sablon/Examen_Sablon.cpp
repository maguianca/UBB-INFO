#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <mpi.h>
#include <iomanip>
#include <map>
#include <algorithm>
#include <cmath>
#include<iomanip>
using namespace std;
#define TAG_C 3     
#define TAG_V 4      
#define TAG_X 5     
#define TAG_R_V 6     
#define TAG_R_C 7     
#define TAG_R_CC 8    
#define TAG_N 9     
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
        ifstream fin("input.txt");
        int n;
        fin >> n;
        vector<int>cartier(n);
        vector<double>temperatura(n);
        for (int i = 0; i < n; i++) {
            fin >> cartier[i] >> temperatura[i];
        }
        int local = n / (p - 1);
        int remaining = n % (p - 1);
        int current = 0;
        int id = 1;
        while (current < n) {
            int length = local + (id <= remaining ? 1 : 0);
            MPI_Ssend(&cartier[current], length, MPI_INT, id, TAG_C, MPI_COMM_WORLD);
            MPI_Ssend(&temperatura[current], length, MPI_DOUBLE, id, TAG_V, MPI_COMM_WORLD);
            id++;
            current += length;
        }
        vector<int>rcart(n);
        vector<int>rcount(n);
        vector<double>rtemp(n);
        map<int, double>temperatura_cartier;
        map<int, int>numar_cartier;
        MPI_Status status;
        int length;
        for (int i = 1; i < p; i++) {
            MPI_Probe(i, TAG_R_C, MPI_COMM_WORLD, &status);
            MPI_Get_count(&status, MPI_INT, &length);
            MPI_Recv(rcart.data(), length, MPI_INT, i, TAG_R_C, MPI_COMM_WORLD, &status);
            MPI_Recv(rcount.data(), length, MPI_INT, i, TAG_R_CC, MPI_COMM_WORLD, &status);
            MPI_Recv(rtemp.data(), length, MPI_DOUBLE, i, TAG_R_V, MPI_COMM_WORLD, &status);
            for (int j = 0; j < length; j++) {
                int c = rcart[j];
                if (temperatura_cartier.find(c) == temperatura_cartier.end()) {
                    temperatura_cartier[c] = rtemp[j];
                    numar_cartier[c] = rcount[j];
                }
                else {
                    temperatura_cartier[c] += rtemp[j];
                    numar_cartier[c] += rcount[j];
                }
            }
        }
        fin.close();

        ofstream fout("output.txt");
        fout << fixed << setprecision(2);
        double suma = 0.0;
        for (const auto& pair : temperatura_cartier) {
            int nei_id = pair.first;
            double temp = pair.second;
            suma += temp;
            fout << "Cartier " << nei_id << " temperatura " << double(temp / numar_cartier[nei_id]) << endl;
        }
        fout << "medie oras " << double(suma / n) << endl;
        cout << "calcul efectual" << endl;
        fout.close();
    }
    else {
        int n;
        MPI_Status status;
        MPI_Probe(0, TAG_C, MPI_COMM_WORLD, &status);
        MPI_Get_count(&status, MPI_INT, &n);
        vector<int>cartier(n);
        vector<double>temperatura(n);
        map<int, double>calcul_temp;
        map<int, int>count;
        MPI_Recv(cartier.data(), n, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        MPI_Recv(temperatura.data(), n, MPI_DOUBLE, 0, TAG_V, MPI_COMM_WORLD, &status);
        int length = 0;
        for (int i = 0; i < n; i++) {
            int cart = cartier[i];
            double temp = temperatura[i];
            if (calcul_temp.find(cart) == calcul_temp.end()) {
                calcul_temp[cart] = temp;
                count[cart] = 1;
                length++;
            }
            else {
                calcul_temp[cart] += temp;
                count[cart]++;
            }
        }
        vector<int>rcart;
        vector<int>rcount;
        vector<double>rtemp;
        for (const auto& pair : calcul_temp) {
            int nei_id = pair.first;
            rcart.push_back(nei_id);;
            rcount.push_back(count[nei_id]);
            rtemp.push_back(calcul_temp[nei_id]);
        }
        MPI_Ssend(rcart.data(), length, MPI_INT, 0, TAG_R_C, MPI_COMM_WORLD);
        MPI_Ssend(rcount.data(), length, MPI_INT, 0, TAG_R_CC, MPI_COMM_WORLD);
        MPI_Ssend(rtemp.data(), length, MPI_DOUBLE, 0, TAG_R_V, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}

