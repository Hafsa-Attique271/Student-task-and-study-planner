#include <iostream>
#include <fstream>
#include <string>

using namespace std ;
int main(){
    ofstream myfile("final.txt");
    myfile<<"My name is Hifza Afridi";
    myfile.close();
    myfile.open("final.txt",ios :: app);
    myfile<<"\ni am gikian";
    myfile.close();

    ifstream rfile("final.txt");
    string line ;
    while (getline(rfile,line));
    {cout<<line<<endl;
    } 
    rfile.close();
    ifstream infile("final.txt");
    if(infile.is_open()){
        cout<<"is open ";

    }else{
        cout<<"is not open";
        
    }




    return 0;


}