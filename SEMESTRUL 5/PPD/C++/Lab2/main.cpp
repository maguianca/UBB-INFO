#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
using namespace std;
vector<int>generateArray(int n, int max){
    vector<int>vec;
    for(int i=0; i<n; i++)
        vec.push_back(rand()%max);
    return vec;
}
int sumArray(const vector<int>&a, const vector<int>&b, vector<int>&c)
{
    int len=a.size();
    auto t0=std::chrono::high_resolution_clock::now();
    for(int i=0; i<len; i++)
        c[i]=a[i]+b[i];
    auto t1=std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
}
int runCycle(const vector<int>&a, const vector<int>&b, vector<int>&c, int p)
{
    vector<thread> threads;
    auto t0=std::chrono::high_resolution_clock::now();
    for(int id=0; id<p; id++){
        threads.emplace_back([id, p, &a, &b, &c](){
            for(int i=id; i<a.size(); i+=p){
                c[i]=a[i]+b[i];
            }
        });
    }
    for(int i=0; i<p; i++)
    {
        threads[i].join();
    }
    auto t1=std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
}
int runBlock(const vector<int>&a, const vector<int>&b, vector<int>&c, int p){
    vector<thread> threads;
    auto t0=std::chrono::high_resolution_clock::now();
    for(int id=0; id<p; id++){
        threads.emplace_back([id, p, &a, &b, &c](){
            int block=a.size()/p;
            int start=id*block;
            int end=start+block;
            if(id==p-1)
                end=a.size();
            for(int i=start; i<end; i++)
            {
                c[i]=a[i]+b[i];
            }
        });
    }
    for(int i=0; i<p; i++)
        threads[i].join();
    auto t1=std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();

}
bool verifyEqual(const vector<int>& X, const vector<int>& Y) {
    if (X.size() != Y.size()) return false;
    for (size_t i = 0; i < X.size(); i++) {
        if (X[i] != Y[i]) return false;
    }
    return true;
}
vector<int>v1(1000000, 0);
vector<int>v2(1000000, 0);
vector<int>v3(1000000, 0);
vector<int>a, b;
int main()
{
    int p=3;
    a=generateArray(1000000, 50000);
    b=generateArray(1000000, 50000);
    int t1=sumArray(a, b, v1);
    int t2=runCycle(a, b, v2, p);
    int t3=runBlock(a, b, v3, p);
    cout << verifyEqual(v1, v2);
    cout << verifyEqual(v1, v3);
    cout << "\n";
    cout << "Sequential " << t1 << "\n";
    cout << "Cyclic: " << t2 << "\n";
    cout << "Block " << t3 << "\n";
    return 0;
}
