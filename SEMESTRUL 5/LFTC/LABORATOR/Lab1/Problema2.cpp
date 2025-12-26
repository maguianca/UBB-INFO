#include <iostream>
using namespace std;
int main() {
    int a;
    int b;
    int aux;
    cout<<"Introduceti a= ";
    cin>>a;
    cout<<"Introduceti b= ";
    cin>>b;
    while(b!=0){
        aux=b;
        b=a%b;
        a=aux;
    }
    cout<<"CMMDC lui a si b este: "<<a<<endl;
    return 0;
}
