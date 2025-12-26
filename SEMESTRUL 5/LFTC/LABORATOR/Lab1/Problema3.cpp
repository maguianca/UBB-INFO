#include <iostream>
using namespace std;
int main() {
    int n;
    int suma;
    int x;
    suma=0;
    cout<<"Introduceti numarul de numere: ";
    cin>>n;
    while(n>0){
        cout<<"x= ";
        cin>>x;
        suma=suma+x;
        n=n-1;
    }
    cout<<"Suma este "<<suma;
    return 0;
}
