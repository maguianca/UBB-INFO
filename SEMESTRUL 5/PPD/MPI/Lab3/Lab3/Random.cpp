#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

void generate(const string& filename, int n) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Eroare la deschiderea fișierului " << filename << endl;
        return;
    }
    vector<int> number(n);
    srand(time(0));
    number[0] = rand() % 9 + 1;
    for (int i = 1; i < n; ++i) {
        number[i] = rand() % 10;
    }
    file << n << "\n";
    for (int digit : number) {
        file << digit << " ";
    }
    file << endl;
    file.close();
    cout << "Salavare in " << filename << endl;
}

int main_random() {
    int n,n2;
    cout << "N= ";
    cin >> n;
    cout << "N2= ";
    cin >> n2;
    generate("C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar1.txt", n);
    generate("C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta4\\Numar2.txt",n2);
    //generate("C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta3\\Numar1.txt",n);
    //generate("C:\\PPD\\MPI\\Lab3\\Debug\\Teste\\Varianta3\\Numar2.txt",n2);
    return 0;
}