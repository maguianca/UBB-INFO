#include <iostream>
#include <fstream>
#include <mpi.h>
#include <vector>
#include <algorithm>
#include <string>
#include <chrono>
#include <cmath>
using namespace std;
pair<vector<unsigned char>, unsigned char>
addition_var3(const vector<unsigned char>& num1, const vector<unsigned char>& num2, unsigned char carry) {
    int size = num1.size();
    vector<unsigned char> result(size);
    for (int i = 0; i < size; ++i) {
        int sum = num1[i] + num2[i] + carry;
        result[i] = sum % 10;
        carry = sum / 10;
    }
    return { result, carry };
}

void varianta3_async(int rank, int size, const string& filename1, const string& filename2, const string& filename3) {
    const int MASTER = 0;

    int workers = size - 1;

    if (rank == MASTER) {
        ifstream f1(filename1), f2(filename2);
        if (!f1.is_open() || !f2.is_open()) {
            cerr << "Eroare la deschiderea fisierelor de intrare!" << endl;
            return;
        }

        int N1, N2;
        f1 >> N1; f2 >> N2;
        int N = max(N1, N2);
        int dif1 = max(0, N - N1);
        int dif2 = max(0, N - N2);
        int chunk_size = (N + workers - 1) / workers;
        vector<vector<unsigned char>> seg1_buffers(workers);
        vector<vector<unsigned char>> seg2_buffers(workers);
        vector<MPI_Request> send_requests;

        int id_proces_curent = workers; 
        int remaining = N;
        int current_chunk_idx = 0;

        while (remaining > 0) {
            int length = min(chunk_size, remaining);
            int worker_rank = id_proces_curent;

            seg1_buffers[current_chunk_idx].resize(length);
            seg2_buffers[current_chunk_idx].resize(length);

            for (int i = length - 1; i >= 0; --i) {
                int d1 = 0, d2 = 0;
                if (dif1 > 0) {
                    dif1--;
                    seg1_buffers[current_chunk_idx][i] = 0;
                }else if (f1 >> d1) seg1_buffers[current_chunk_idx][i] = static_cast<unsigned char>(d1); else seg1_buffers[current_chunk_idx][i] = 0;
                if (dif2 > 0) {
                    dif2--;
                    seg2_buffers[current_chunk_idx][i] = 0;
                }else if (f2 >> d2) seg2_buffers[current_chunk_idx][i] = static_cast<unsigned char>(d2); else seg2_buffers[current_chunk_idx][i] = 0;
            }
            MPI_Request req1, req2;
            MPI_Isend(seg1_buffers[current_chunk_idx].data(), length, MPI_UNSIGNED_CHAR, worker_rank, 0, MPI_COMM_WORLD, &req1);
            MPI_Isend(seg2_buffers[current_chunk_idx].data(), length, MPI_UNSIGNED_CHAR, worker_rank, 1, MPI_COMM_WORLD, &req2);

            send_requests.push_back(req1);
            send_requests.push_back(req2);

            id_proces_curent--;
            current_chunk_idx++;
            remaining -= length;
        }

        MPI_Waitall(send_requests.size(), send_requests.data(), MPI_STATUSES_IGNORE);
        unsigned char final_carry = 0;
        MPI_Request carry_req;
        int last_worker_rank = workers;
        MPI_Irecv(&final_carry, 1, MPI_UNSIGNED_CHAR, last_worker_rank, 3, MPI_COMM_WORLD, &carry_req);

        vector<vector<unsigned char>> result_buffers(workers);
        vector<MPI_Request> recv_requests(workers);

        for (int id = 1; id <= workers; ++id) {
            int idx = workers - id;
            int length = min(chunk_size, max(0, N - idx * chunk_size));
            result_buffers[id - 1].resize(length);
            MPI_Irecv(result_buffers[id - 1].data(), length, MPI_UNSIGNED_CHAR, id, 2, MPI_COMM_WORLD, &recv_requests[id - 1]);
        }

        MPI_Waitall(workers, recv_requests.data(), MPI_STATUSES_IGNORE);
        MPI_Wait(&carry_req, MPI_STATUS_IGNORE);
        ofstream fout(filename3);
        if (final_carry)
            fout << (int)final_carry << " ";
        for (int id = workers; id >= 1; --id) {
            int length = result_buffers[id - 1].size();
            const auto& result = result_buffers[id - 1];

            for (int i = length - 1; i >= 0; --i)
                fout << (int)result[i] << " ";
        }
        fout << endl;
    }
    else {
        MPI_Status status;
        MPI_Probe(MASTER, 0, MPI_COMM_WORLD, &status);
        int length;
        MPI_Get_count(&status, MPI_UNSIGNED_CHAR, &length);

        vector<unsigned char> num1(length), num2(length);
        MPI_Request num1_req, num2_req;

        MPI_Irecv(num1.data(), length, MPI_UNSIGNED_CHAR, MASTER, 0, MPI_COMM_WORLD, &num1_req);
        MPI_Irecv(num2.data(), length, MPI_UNSIGNED_CHAR, MASTER, 1, MPI_COMM_WORLD, &num2_req);

        unsigned char carry = 0;
        MPI_Request carry_recv_req;
        int prev_rank = rank - 1;
        bool waiting_for_carry = (rank > 1);

        if (waiting_for_carry) {
            MPI_Irecv(&carry, 1, MPI_UNSIGNED_CHAR, prev_rank, 3, MPI_COMM_WORLD, &carry_recv_req);
        }

        MPI_Wait(&num1_req, MPI_STATUS_IGNORE);
        MPI_Wait(&num2_req, MPI_STATUS_IGNORE);

        if (waiting_for_carry) {
            MPI_Wait(&carry_recv_req, MPI_STATUS_IGNORE);
        }

        pair<vector<unsigned char>, unsigned char> sum_pair = addition_var3(num1, num2, carry);
        vector<unsigned char> result = sum_pair.first;
        unsigned char new_carry = sum_pair.second;

        MPI_Request carry_send_req;
        int dest_rank;

        if (rank == workers) { 
            dest_rank = MASTER;
        }
        else {
            dest_rank = rank + 1;
        }

        MPI_Isend(&new_carry, 1, MPI_UNSIGNED_CHAR, dest_rank, 3, MPI_COMM_WORLD, &carry_send_req);

        MPI_Request result_send_req;
        MPI_Isend(result.data(), length, MPI_UNSIGNED_CHAR, MASTER, 2, MPI_COMM_WORLD, &result_send_req);

        MPI_Wait(&carry_send_req, MPI_STATUS_IGNORE);
        MPI_Wait(&result_send_req, MPI_STATUS_IGNORE);
    }
}


bool equal_files_v3(const string& file1, const string& file2) {
    ifstream f1(file1);
    ifstream f2(file2);
    if (!f1 || !f2) return false;

    string line1, line2;
    while (getline(f1, line1) && getline(f2, line2)) {
        if (line1 != line2) return false;
    }
    return f1.eof() && f2.eof();
}

int main_var3(int argc, char** argv) {
    auto start = chrono::high_resolution_clock::now();
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    string filename1 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar1.txt";
    string filename2 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar2.txt";
    string filename3 = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar3Varianta3.txt"; 
    string file_test = "C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar3.txt";

    varianta3_async(rank, size, filename1, filename2, filename3);

    MPI_Finalize();
    auto end = chrono::high_resolution_clock::now();
    auto totalTime = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
    cout << "Timp: " << totalTime << " ns" << endl;
    if (equal_files_v3(filename3, file_test)) {
        cout << "Fisierele corespund" << endl;
    }
    else {
        cout << "Fisierele nu corespund" << endl;
    }
    return 0;
}