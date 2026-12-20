#include<iostream>
using namespace std ;

void print(int*p){
    *p=3;
}
int main(){
int a=2;
print(&a);
cout<<a;


}