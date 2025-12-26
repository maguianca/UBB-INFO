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
#include<math.h>
using namespace std;
#define TAG_C 3     
#define TAG_V 4      
#define TAG_V_X 5     
#define TAG_V_Y 10     
#define TAG_R_V 6     
#define TAG_SUM 7     
#define TAG_R_CC 8    
#define TAG_N 9 
void generare_random() {
    ofstream f("points2.txt");
    srand(time(NULL));
    f << 1000 << endl;
    for (int i = 1; i <= 1000; i++) {
        double val1 = ((double)rand() / RAND_MAX) * 100.0;
        double val2 = ((double)rand() / RAND_MAX) * 100.0;
        f << val1 << " " << val2 << " ";

    }
    f.close();
}
double distanta(double x1, double x2, double y1, double y2) {
    return sqrt(pow((x1 - x2), 2) + pow((y1 - y2), 2));
}
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, p;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    generare_random();
    if (p < 2) {
        if (rank == 0) cout << "Eroare: Sunt necesare cel putin 2 procese." << endl;
        MPI_Finalize();
        return 0;
    }

    const int num_workers = p - 1;
    if (rank == 0) {
        ifstream fin("points.txt");
        int n;
        fin >> n;
        vector<double>coordonata_x(n);
        vector<double>coordonata_y(n);
        for (int i = 0; i < n; i++) {
            fin >> coordonata_x[i] >> coordonata_y[i];
        }
        //avem n-1 distante
        int local = (n - 1) / p;
        int remainder = (n - 1) % p;
        int local_proces0 = local + (remainder > 0 ? 1 : 0);
        vector<double>vectorx;
        vector<double>vectory;
        int length0 = local_proces0 * 2 - 1;
        for (int i = 0; i < length0; i++) {
            vectorx.push_back(coordonata_x[i]);
            vectory.push_back(coordonata_y[i]);
        }
        int id = 1;
        int current = length0;
        current--;
        while (current < n) {
            int length = local + (id < remainder ? 1 : 0);
            vector<double>coor_x;
            vector<double>coor_y;
            int numar_punct;
            if (length == 1) numar_punct = 2;
            else numar_punct = length * 2 - 1;
            cout << "id " << id << " current " << current << endl;
            MPI_Ssend(&numar_punct, 1, MPI_INT, id, TAG_N, MPI_COMM_WORLD);
            for (int i = 0; i < numar_punct; i++) {
                coor_x.push_back(coordonata_x[current]);
                coor_y.push_back(coordonata_y[current]);
                current++;
            }
            current--;
            cout << "dupa id " << id << " current " << current << endl;
            MPI_Ssend(coor_x.data(), numar_punct, MPI_DOUBLE, id, TAG_V_X, MPI_COMM_WORLD);
            MPI_Ssend(coor_y.data(), numar_punct, MPI_DOUBLE, id, TAG_V_Y, MPI_COMM_WORLD);
            id++;
        }
        double suma = 0.0;
        for (int i = 0; i < length0 - 1; i++) {
            double dist = distanta(vectorx[i], vectorx[i + 1], vectory[i], vectory[i + 1]);
            suma += dist;
        }
        MPI_Ssend(&suma, 1, MPI_DOUBLE, 1, TAG_SUM, MPI_COMM_WORLD);
        ofstream fout("output.txt");
        double result_sum;
        MPI_Status status;
        MPI_Recv(&result_sum, 1, MPI_DOUBLE, p - 1, TAG_SUM, MPI_COMM_WORLD, &status);
        fout << "Suma totala a distantelor este " << result_sum << endl;
        cout << "calcul efectual" << endl;

    }
    else {
        vector<double>coordonata_x;
        vector<double>coordonata_y;
        int n;
        MPI_Status status;
        MPI_Recv(&n, 1, MPI_INT, 0, TAG_N, MPI_COMM_WORLD, &status);
        MPI_Recv(coordonata_x.data(), n, MPI_DOUBLE, 0, TAG_V_X, MPI_COMM_WORLD, &status);
        MPI_Recv(coordonata_y.data(), n, MPI_DOUBLE, 0, TAG_V_Y, MPI_COMM_WORLD, &status);
        double sum;
        MPI_Recv(&sum, 1, MPI_DOUBLE, rank - 1, TAG_SUM, MPI_COMM_WORLD, &status);
        cout << "rank " << rank << "sum " << sum << endl;
        for (int i = 0; i < n - 1; i++) {
            double dist = distanta(coordonata_x[i], coordonata_x[i + 1], coordonata_y[i], coordonata_y[i + 1]);
            sum += dist;
        }
        if (rank != p - 1) {
            MPI_Ssend(&sum, 1, MPI_DOUBLE, rank + 1, TAG_SUM, MPI_COMM_WORLD);
        }
        else {
            MPI_Ssend(&sum, 1, MPI_DOUBLE, 0, TAG_SUM, MPI_COMM_WORLD);
        }
    }

    MPI_Finalize();
    return 0;
}

