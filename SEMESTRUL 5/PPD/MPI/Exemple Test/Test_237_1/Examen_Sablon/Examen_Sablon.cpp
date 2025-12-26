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
#define TAG_R_MIN 6     
#define TAG_R_MAX 7     
#define TAG_R_MED 8   
#define TAG_N 10
#define TAG_NR 11
void generare_random() {
    ofstream f("input2.txt");
    srand(time(NULL));
    f << 59 * 16 << endl;
    for (int i = 1; i <= 16; i++) {
        for (int j = 0; j < 59; j++) {
            f << i<< " " << rand() % 21 + 10<<endl;
        }

    }
    f.close();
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
        ifstream fin("input2.txt");
        int n;
        fin >> n;
        map<int, vector<double>>temperatura;
        map<int, int>numar_temperatura;
        vector<int>cartiere;
        int count = 0;
        for (int i = 0; i < n; i++) {
            int cart;
            double temp;
            fin >> cart >> temp;
            temperatura[cart].push_back(temp);
            if (numar_temperatura.find(cart) == numar_temperatura.end()) {
                numar_temperatura[cart] = 1;
                count++;
                cartiere.push_back(cart);
            }
            else
                numar_temperatura[cart]++;
        }
        fin.close();
        int local = count / (p - 1);
        int remainder = count % (p - 1);
        vector<double>medii(count);
        vector<MPI_Request>requests;
        int c = 0;
        for (int i = 1; i < p; i++) {
            int length = local + (i <= remainder ? 1 : 0);
            //cout << "i " << i << "length " << length << endl;
            MPI_Ssend(&length, 1, MPI_INT, i, TAG_C, MPI_COMM_WORLD);
            for (int j = 0; j < length; j++) {
                int cartier = cartiere[c];
                int size = temperatura[cartier].size();
                MPI_Ssend(&size, 1, MPI_INT, i, TAG_N, MPI_COMM_WORLD);
                MPI_Ssend(temperatura[cartier].data(), temperatura[cartier].size(), MPI_DOUBLE, i, TAG_V, MPI_COMM_WORLD);
                //cout << "temp cartier" << temperatura[cartier].size() << endl;
                MPI_Request req;
                MPI_Irecv(&medii[c], 1, MPI_DOUBLE, i, TAG_R_MED, MPI_COMM_WORLD, &req);
                requests.push_back(req);
                c++;
            }
        }
        //cout << "count " << count << " c " << c << endl;
        MPI_Waitall(count, requests.data(), MPI_STATUSES_IGNORE);
        ofstream fout("output.txt");
        fout << fixed << setprecision(2);
        for (int i = 0; i < count; i++) {
            fout << "Cartier " << cartiere[i]<< " medie " << medii[i] << endl;
        }
        cout << "Calcul efectuat" << endl;
        fout.close();
    }
    else {
        int nr,n;
        MPI_Status status;
        MPI_Recv(&nr, 1, MPI_INT, 0, TAG_C, MPI_COMM_WORLD, &status);
        //cout << "rank " << rank << "nr " << nr << endl;
        vector<double>media;
        vector<double>minim;
        vector<double>maxim;
        vector<double>resultv;
        for (int i = 0; i < nr; i++) {
            int n;
            MPI_Recv(&n, 1, MPI_INT, 0, TAG_N, MPI_COMM_WORLD, &status);
            resultv.resize(n);
            MPI_Recv(resultv.data(), n, MPI_DOUBLE, 0, TAG_V, MPI_COMM_WORLD, &status);
            //cout << "for rank " << rank << " n " << n << endl;
            double med = 0;
            double min = 40;
            double max = -1;
            for (int j = 0; j < n; j++) {
                med += resultv[j];
                //cout << "for rank " << rank << " result " << resultv[j] << endl;
                if (min > resultv[j])min = resultv[j];
                if (max < resultv[j]) max = resultv[j];
            }
            med = med / n;
            cout << "media " << med<<endl;
            media.push_back(med);
            minim.push_back(min);
            maxim.push_back(max);
        }
        if (rank != 1) {
            vector<MPI_Request>requests(nr);
            MPI_Request req;
            MPI_Ssend(&nr, 1, MPI_INT, 1, TAG_NR, MPI_COMM_WORLD);
            for (int i = 0; i < nr; i++) {
                MPI_Isend(&media[i], 1, MPI_DOUBLE, 0, TAG_R_MED, MPI_COMM_WORLD, &req);
                requests.push_back(req);
                MPI_Ssend(&maxim[i], 1, MPI_DOUBLE, 1, TAG_R_MAX, MPI_COMM_WORLD);
                MPI_Ssend(&minim[i], 1, MPI_DOUBLE, 1, TAG_R_MIN, MPI_COMM_WORLD);
            }
            MPI_Waitall(nr, requests.data(), MPI_STATUSES_IGNORE);
        }
        else {
            vector<MPI_Request>requests(nr);
            MPI_Request req;
            for (int i = 0; i < nr; i++) {
                MPI_Isend(&media[i], 1, MPI_DOUBLE, 0, TAG_R_MED, MPI_COMM_WORLD, &req);
                requests.push_back(req);
            }
            MPI_Waitall(nr, requests.data(), MPI_STATUSES_IGNORE);
            double min_global = 40;
            double max_global = -1;
            for (int i = 0; i < nr; i++) {
                if (min_global > minim[i])min_global = minim[i];
                if (max_global < maxim[i])max_global = maxim[i];
            }
            for (int i = 2; i < p; i++) {
                double min_local, max_local;
                int nr;
                MPI_Recv(&nr, 1, MPI_INT, i, TAG_NR, MPI_COMM_WORLD,MPI_STATUS_IGNORE);
                for (int j = 0; j < nr; j++) {
                    MPI_Recv(&max_local, 1, MPI_DOUBLE, i, TAG_R_MAX, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                    MPI_Recv(&min_local, 1, MPI_DOUBLE, i, TAG_R_MIN, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                    //cout << "i " << i << " max si min " << max_local << " " << min_local << endl;
                    if (max_global < max_local)max_global = max_local;
                    if (min_global > min_local)min_global = min_local;
                }
            }
            ofstream fout2("min-max.txt");
            fout2 << "Min global " << min_global << endl;
            fout2 << "Max global " << max_global << endl;
            fout2.close();
        }


    }

    MPI_Finalize();
    return 0;
}

