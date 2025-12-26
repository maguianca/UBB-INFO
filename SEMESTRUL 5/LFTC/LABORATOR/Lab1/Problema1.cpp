#include <iostream>
using namespace std;
int main() {
    float pi=3.1415;
    float aria;
    float perimetru;
    float raza;
    cout<<"Introduceti raza:";
    cin>> raza;
    perimetru = 2*pi*raza;
    aria=raza*raza*pi;
    cout<<"\nPerimetrul este "<<perimetru;
    cout<<"\nAria este "<<aria;
    return 0;
}
