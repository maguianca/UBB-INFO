#include <iostream>
#include <fstream>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <chrono>
#include <string>
#include <iterator>

using namespace std;

vector<unsigned int> read_number(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Eroare: Nu s-a putut deschide fisierul: " << filename << endl;
        throw runtime_error("File not found or access denied.");
    }
    int length;
    file >> length;
    vector<unsigned int> number(length,0);
    for (int i = 0; i < length; ++i) {
        int digit;
        file >> digit;
        number[length - 1 - i] = digit;
    }
    return number;
}

vector<unsigned int> addition(const vector<unsigned int>& first_number, const vector<unsigned int>& second_number) {
    int size = max(first_number.size(), second_number.size());
    vector<unsigned int> result_number(size + 1, 0);

    unsigned int carry = 0;

    for (int i = 0; i < size; ++i) {
        unsigned int first_number_digit = (i < first_number.size()) ? first_number[i] : 0;
        unsigned int second_number_digit = (i < second_number.size()) ? second_number[i] : 0;

        unsigned int sum = first_number_digit + second_number_digit + carry;
        result_number[i] = (sum % 10);
        carry = sum / 10;
    }
    if (carry > 0) {
        result_number[size] = carry;
    }
    while (result_number.size() > 1 && result_number.back() == 0) {
        result_number.pop_back();
    }
    return result_number;
}

void write_number(const string& filename, const vector<unsigned int>& number) {
    ofstream file(filename);
    if (!file) {
        cerr << "Eroare la deschiderea fisierului " << filename << endl;
        return;
    }
    file << number.size() << "\n";
    copy(number.rbegin(), number.rend(),
    ostream_iterator<int>(file, " "));
    file << endl;
    cout << "Rezultatul a fost scris "<< endl;
}

bool equal_files(const string& file1, const string& file2) {
    ifstream f1(file1);
    ifstream f2(file2);
    if (!f1 || !f2) return false;

    string line1, line2;
    while (getline(f1, line1) && getline(f2, line2)) {
        if (line1 != line2) return false;
    }
    return f1.eof() && f2.eof();
}



int main_secvential(int argc, char** argv) {
    auto start = chrono::high_resolution_clock::now();
    vector<unsigned int> number1 = read_number("C:/PPD/MPI/Lab3/Debug/Teste/Varianta4/Numar1.txt");
    vector<unsigned int> number2 = read_number("C:/PPD/MPI/Lab3/Debug/Teste/Varianta4/Numar2.txt");
    vector<unsigned int> final_number = addition(number1, number2);

    auto end =chrono::high_resolution_clock::now();
    auto totalTime = chrono::duration_cast<chrono::nanoseconds>(end-start).count();
    cout << "Timp: " << totalTime << " ns" << endl;

    write_number("C:/PPD/MPI/Lab3/Debug/Teste/Varianta4/RezultatSecvential.txt",final_number);

    if (equal_files("C:/PPD/MPI/Lab3/Debug/Teste/Varianta4/RezultatSecvential.txt", "C:/PPD/MPI/Lab3/Debug/Teste/Varianta1/Rezultat.txt")) {
        cout << "Fisierele corespund" << endl;
    }
    else {
        cout << "Fisierele nu corespund" << endl;
    }
    return 0;
}