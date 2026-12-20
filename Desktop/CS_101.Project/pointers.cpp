#include<iostream>
using namespace std ;
int main (){
int number=10;
int *p=&number;
*p=31;
cout<<p<<endl;
cout<<*p<<endl;
cout<<number<<endl;
return 0;


}