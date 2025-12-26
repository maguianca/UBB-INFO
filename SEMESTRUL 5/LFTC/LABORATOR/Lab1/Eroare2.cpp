//
// Erori in MLP dar nu C++
//
#include <iostream>
using namespace std;
int main() {
    int n,suma=0,x; //eroare MLP fiecare declarare trebuie pe linie diferita
    cout<<"Introduceti numarul de numere: ";
    cin>>n;
    for (int i = 1;; i++) { //eroare MLP de declarare
        if (i > n) break;
        cout<<"x= ";
        cin>>x;
        suma=suma+x;
    }
    cout<<"Suma este "<<suma;
    return 0;
}
