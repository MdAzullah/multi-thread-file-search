#include<iostream>
#include<fstream>
using namespace std;

void GetAndSearchFile(){
    string File_Name;
    string Keword_Search;


    cout<<"Enter The Keyword for Search :";
    cin>>Keword_Search;

    ifstream MyReadFile(File_Name);

    if(!MyReadFile){
        cout << "Error opening file\n";
        return ;
    }

    string line;
    bool found = false;

    while (getline( MyReadFile, line)){
        if(line.find(Keword_Search) != string::npos){
            cout << "Found :"<<Keword_Search<<endl;
            found = true;
        }
    }

    if(!found){
        cout<<"Keyword not found\n";
    }
    MyReadFile.close();
}



int main(){

    GetAndSearchFile();
    return 0;
}