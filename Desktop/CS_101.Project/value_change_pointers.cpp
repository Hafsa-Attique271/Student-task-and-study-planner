#include<iostream>
using namespace std ;
int main(){
    int a=5;
    int b=7;
    int*p=&a;
    p=&b;
    cout<<a<<endl;
    cout<<b<<endl;
    cout<<*p<<endl;
    cout<<p<<endl;
    return 0;
}