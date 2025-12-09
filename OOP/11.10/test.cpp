#include<iostream>
#include<string>

#include<vector>
#include<fstream>
using namespace std;

int main() {
/*ofstream ("test.txt")<< "Hello, World!" <<endl<<"你好" ;

ifstream file("test.txt");
string line;
while (getline(file, line)) {
cout << line << endl;
}*/
ifstream file1("data.txt");
string line1;
while (getline(file1, line1)) { 
    cout << line1 <<"4"<< endl;
    };
    file1.close();
    return 0;
}
