#include<iostream>
using namespace std;
int main(){
    int num[4]={1,5,6,9};
    int*p;
    p=&num[0];
    cout<<*(p+3);
    return 0 ;
}