// Proiect CUDA: Convolutie In-Place cu Spatiu O(N)
// Data: 2026
// Implementare: Rolling Buffer Line Strategy

#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cuda_runtime.h>

using namespace std;


#define CHECK_CUDA(call) \
    { \
        cudaError_t err = call; \
        if (err != cudaSuccess) { \
            fprintf(stderr, "CUDA Error: %s la linia %d\n", cudaGetErrorString(err), __LINE__); \
            exit(1); \
        } \
    }

// Functie __device__ pentru a limita indicii (Clamping) - Bordare virtuala
__device__ int clamp(int x, int limit) {
    return (x < 0) ? 0 : (x >= limit) ? limit - 1 : x;
}

// KERNEL: Proceseaza O SINGURA LINIE (distributie pe pixeli/coloane)
// Primeste liniile "de sus" si "curenta" din buffer (originale) si citeste linia "de jos" direct din matrice
__global__ void convolutionRowKernel(int* d_matrix, int* d_prev, int* d_curr, int* d_kernel,
                                     int N, int M, int row_idx) {

    // Indexul coloanei (pixelului) pe care il proceseaza acest fir
    int j = blockIdx.x * blockDim.x + threadIdx.x;

    if (j >= M) return; // Afara din matrice

    int sum = 0;

    // Kernel 3x3 desfasurat
    // Avem nevoie de:
    // Randul i-1: Luat din d_prev (pentru ca in matricea globala a fost deja suprascris)
    // Randul i:   Luat din d_curr (pentru ca il suprascriem acum)
    // Randul i+1: Luat din d_matrix (inca e neatins)

    // --- Randul i-1 (folosind d_prev) ---
    // d_prev contine exact linia row_idx-1.
    // Daca row_idx == 0, d_prev trebuie tratat ca bordura (simulam clamp)
    // Logica simplificata: d_prev a fost incarcat corect de pe Host

    // Vecini (Stanga, Centru, Dreapta)
    int col_L = clamp(j - 1, M);
    int col_C = j;
    int col_R = clamp(j + 1, M);

    // KERNEL ROW 0 (corespunde imaginii row - 1)
    // Citim din d_prev
    sum += d_prev[col_L] * d_kernel[0];
    sum += d_prev[col_C] * d_kernel[1];
    sum += d_prev[col_R] * d_kernel[2];

    // KERNEL ROW 1 (corespunde imaginii row)
    // Citim din d_curr
    sum += d_curr[col_L] * d_kernel[3];
    sum += d_curr[col_C] * d_kernel[4];
    sum += d_curr[col_R] * d_kernel[5];

    // KERNEL ROW 2 (corespunde imaginii row + 1)
    // Citim direct din matricea globala (daca nu suntem la ultima linie)
    int row_next_idx = clamp(row_idx + 1, N);

    // Daca row_idx + 1 este valid, citim din matrice. Daca e ultima linie, clamp-ul ne da row_idx (ultimul)
    // DAR, atentie: daca row_idx e ultimul, row_idx+1 "fizic" nu exista.
    // Trebuie sa citim din d_curr daca suntem la ultima linie pentru a simula bordura de jos?
    // Conform bordarii: f[N, j] = f[N-1, j]. Adica folosim linia curenta.

    int val_L, val_C, val_R;

    if (row_idx == N - 1) {
        // Suntem la ultima linie, "vecinul de jos" este tot linia curenta (d_curr)
        val_L = d_curr[col_L];
        val_C = d_curr[col_C];
        val_R = d_curr[col_R];
    } else {
        // Citim din matricea globala (viitorul)
        val_L = d_matrix[row_next_idx * M + col_L];
        val_C = d_matrix[row_next_idx * M + col_C];
        val_R = d_matrix[row_next_idx * M + col_R];
    }

    sum += val_L * d_kernel[6];
    sum += val_C * d_kernel[7];
    sum += val_R * d_kernel[8];

    // Scriem rezultatul IN-PLACE (suprascriem linia curenta in memoria globala)
    d_matrix[row_idx * M + j] = sum;
}


int main() {
    // 1. Configurare si Generare Date
    const char* inputFile = "date.txt";
    const char* outputFile = "output.txt";

    // Generam un fisier de test daca nu exista (sau il regeneram)
    int N_in = 1000, M_in = 1000; // Dimensiuni implicite
    // generateInputFile(inputFile, N_in, M_in); // Decomenteaza pentru a genera

    // 2. Citire Date
    ifstream fin(inputFile);
    if (!fin.is_open()) {
        cerr << "Nu s-a putut deschide " << inputFile << ". Generam unul acum..." << endl;
        generateInputFile(inputFile, N_in, M_in);
        fin.open(inputFile);
    }

    int N, M;
    fin >> N >> M;

    size_t size_bytes = N * M * sizeof(int);
    int* h_matrix = new int[N * M]; // Alocare dinamica Host

    for (int i = 0; i < N * M; i++) {
        fin >> h_matrix[i];
    }
    fin.close();

    // Definim Kernel-ul 3x3
    int h_kernel[9] = {
        0, 1,0,
        0,0,0,
        0,0,0
    }; // Exemplu: Sharpen Filter

    // Exemplu din cerinta (calculul manual):
    // int h_kernel[9] = {0, 1, 0, 0, 0, 0, 0, 0, 0}; // Poti modifica aici kernelul

    // 3. Alocare GPU (FARA matrice rezultat, doar matricea initiala)
    int *d_matrix, *d_kernel;
    CHECK_CUDA(cudaMalloc(&d_matrix, size_bytes));
    CHECK_CUDA(cudaMalloc(&d_kernel, 9 * sizeof(int)));

    // Copiem datele
    CHECK_CUDA(cudaMemcpy(d_matrix, h_matrix, size_bytes, cudaMemcpyHostToDevice));
    CHECK_CUDA(cudaMemcpy(d_kernel, h_kernel, 9 * sizeof(int), cudaMemcpyHostToDevice));

    // 4. Alocare Vectori Temporari (Complexitate Spatiu O(M) - latimea imaginii)
    int *d_row_prev, *d_row_curr;
    CHECK_CUDA(cudaMalloc(&d_row_prev, M * sizeof(int)));
    CHECK_CUDA(cudaMalloc(&d_row_curr, M * sizeof(int)));

    // 5. Executia Convolutiei
    // Strategie: Iteram pe HOST prin linii, dar lansam KERNEL pentru pixeli.
    // Folosim d_row_prev si d_row_curr ca buffer pentru a nu pierde datele originale.

    int threadsPerBlock = 256;
    int blocksPerGrid = (M + threadsPerBlock - 1) / threadsPerBlock;

    cout << "Start Procesare CUDA..." << endl;

    // Initializare buffer:
    // Pentru prima linie (i=0), linia "anterioara" este tot linia 0 (bordare).
    // Linia "curenta" este linia 0.
    CHECK_CUDA(cudaMemcpy(d_row_prev, d_matrix, M * sizeof(int), cudaMemcpyDeviceToDevice)); // Row 0 -> prev
    CHECK_CUDA(cudaMemcpy(d_row_curr, d_matrix, M * sizeof(int), cudaMemcpyDeviceToDevice)); // Row 0 -> curr

    for (int i = 0; i < N; i++) {
        // Lansam kernelul pentru linia i
        // Kernelul citeste din bufferele noastre si din d_matrix[i+1] (daca exista)
        // Scrierea se face direct in d_matrix[i], suprascriind datele vechi (dar noi le avem salvate in d_row_curr!)

        convolutionRowKernel<<<blocksPerGrid, threadsPerBlock>>>(d_matrix, d_row_prev, d_row_curr, d_kernel, N, M, i);

        // Sincronizam pentru a fi siguri ca linia i a fost scrisa
        cudaDeviceSynchronize();

        // Pregatire pentru pasul urmator (i+1):
        // Vechiul "curent" (originalul liniei i) devine noul "anterior" (originalul liniei i-1 pentru pasul urmator)
        CHECK_CUDA(cudaMemcpy(d_row_prev, d_row_curr, M * sizeof(int), cudaMemcpyDeviceToDevice));

        // Noul "curent" trebuie sa fie linia i+1 originala (pe care o vom procesa la pasul urmator)
        // O citim din matrice INAINTE ca ea sa fie procesata.
        if (i < N - 1) {
            CHECK_CUDA(cudaMemcpy(d_row_curr, d_matrix + (i + 1) * M, M * sizeof(int), cudaMemcpyDeviceToDevice));
        } else {
            // Daca suntem la ultima linie, urmatoarea iteratie nu exista, dar pentru corectitudine logică,
            // copiem tot ultima linie (bordare)
             CHECK_CUDA(cudaMemcpy(d_row_curr, d_matrix + (N - 1) * M, M * sizeof(int), cudaMemcpyDeviceToDevice));
        }
    }

    CHECK_CUDA(cudaGetLastError());
    cout << "Procesare finalizata." << endl;

    // 6. Copiere rezultat inapoi (in aceeasi matrice host)
    CHECK_CUDA(cudaMemcpy(h_matrix, d_matrix, size_bytes, cudaMemcpyDeviceToHost));

    // 7. Scriere Output
    ofstream fout(outputFile);
    fout << N << " " << M << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            fout << h_matrix[i * N + j] << " ";
        }
        fout << endl;
    }
    fout.close();

    // 8. Curatenie
    delete[] h_matrix;
    cudaFree(d_matrix);
    cudaFree(d_kernel);
    cudaFree(d_row_prev);
    cudaFree(d_row_curr);

    cout << "Date salvate in " << outputFile << endl;

    return 0;
}