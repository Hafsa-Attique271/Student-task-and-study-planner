#include<iostream>
#include<fstream>
using namespace std ;
int main(){
    ofstream myfile("final.txt");
    myfile<<"2 4 6";
    myfile.close();

    ifstream nfile("final.txt");
    int num;
    int sum=0;
    while(nfile>>num){
        sum=sum+num;

    }cout<<sum;

  return 0;


}