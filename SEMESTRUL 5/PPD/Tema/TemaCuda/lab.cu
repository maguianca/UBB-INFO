#include <iostream>
#include <fstream>
#include <cuda_runtime.h>
#include <chrono>

using namespace std;

__device__ int clamp(int x, int limit) {
    return (x < 0) ? 0 : (x >= limit) ? limit - 1 : x;
}

__global__ void convolutionRowKernel(int* d_matrix, int* d_prev, int* d_curr, int* d_kernel, int N, int M, int row_idx) {
    int j = blockIdx.x * blockDim.x + threadIdx.x;
    if (j >= M) return;

    int sum = 0;
    int col_L = clamp(j - 1, M);
    int col_C = j;
    int col_R = clamp(j + 1, M);

    sum += d_prev[col_L] * d_kernel[0];
    sum += d_prev[col_C] * d_kernel[1];
    sum += d_prev[col_R] * d_kernel[2];

    sum += d_curr[col_L] * d_kernel[3];
    sum += d_curr[col_C] * d_kernel[4];
    sum += d_curr[col_R] * d_kernel[5];

    int row_next_idx = clamp(row_idx + 1, N);
    int val_L, val_C, val_R;

    if (row_idx == N - 1) {
        val_L = d_curr[col_L];
        val_C = d_curr[col_C];
        val_R = d_curr[col_R];
    } else {
        val_L = d_matrix[row_next_idx * M + col_L];
        val_C = d_matrix[row_next_idx * M + col_C];
        val_R = d_matrix[row_next_idx * M + col_R];
    }

    sum += val_L * d_kernel[6];
    sum += val_C * d_kernel[7];
    sum += val_R * d_kernel[8];

    d_matrix[row_idx * M + j] = sum;
}

int main() {
    ifstream fin("date.txt");
    
    if (!fin.is_open()) {
        cerr << "Eroare: Nu s-a putut deschide fisierul!" << endl;
        return 1;
    }

    int N, M, threadsPerBlockInput;

    fin >> N;
    fin >> M;
    fin >> threadsPerBlockInput;

    int* h_matrix = new int[N * M];
    
    for(int i = 0; i < N * M; i++) {
        fin >> h_matrix[i];
    }

    int h_kernel[9];
    for(int i = 0; i < 9; i++) {
        fin >> h_kernel[i];
    }
    
    fin.close(); 
    int *d_matrix, *d_buffer, *d_temp_row, *d_kernel;

    cudaMalloc(&d_matrix, N * M * sizeof(int));
    cudaMalloc(&d_buffer, M * sizeof(int));
    cudaMalloc(&d_temp_row, M * sizeof(int));
    cudaMalloc(&d_kernel, 9 * sizeof(int));

    cudaMemcpy(d_matrix, h_matrix, N * M * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_kernel, h_kernel, 9 * sizeof(int), cudaMemcpyHostToDevice);

    cudaMemcpy(d_buffer, d_matrix, M * sizeof(int), cudaMemcpyDeviceToDevice);

    int threadsPerBlock = threadsPerBlockInput; 
    int blocksPerGrid = (M + threadsPerBlock - 1) / threadsPerBlock;

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        cudaMemcpy(d_temp_row, d_matrix + (i * M), M * sizeof(int), cudaMemcpyDeviceToDevice);
        convolutionRowKernel<<<blocksPerGrid, threadsPerBlock>>>(d_matrix, d_buffer, d_temp_row, d_kernel, N, M, i);
        cudaMemcpy(d_buffer, d_temp_row, M * sizeof(int), cudaMemcpyDeviceToDevice);
    }
	cudaDeviceSynchronize();
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    cudaMemcpy(h_matrix, d_matrix, N * M * sizeof(int), cudaMemcpyDeviceToHost);


    cout<<duration.count()*1./1000.0<<"\n";

    ofstream fout("output.txt");
    for(int i=0; i<N; i++) {
        for(int j=0; j<M; j++) {
            fout<< h_matrix[i*M + j]<<' ';
        }
        fout << endl;
    }
    delete[] h_matrix;
    cudaFree(d_matrix);
    cudaFree(d_buffer);
    cudaFree(d_temp_row);
    cudaFree(d_kernel);

    return 0;
}