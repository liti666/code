#include<iostream>
using namespace std;
struct Node {
	int data;
	Node* next;
};
int main() {

	cout <<"char:" <<sizeof(char) << endl;
	cout <<"bool:" <<sizeof(bool) << endl;
	cout <<"short:" <<sizeof(short) << endl;
	cout <<"long:" <<sizeof(long) << endl;
	cout <<"int*:" << sizeof(int*) << endl;
	cout <<"float:" <<sizeof(float) << endl;
	cout <<"double:"<< sizeof(double) << endl;
	cout <<"int:" <<sizeof(int) << endl;
	cout << "Node:"<<sizeof(Node) << endl;
	cout <<"signed N:" << sizeof(signed int) << endl;

	int a{ 5 };
	int b{ 10 };
	int(*p) = &a;
	p = &b;
	cout << *p << endl;
	cout << p << endl;
	p = nullptr;
	cout << *p << endl;
	cout << p << endl;
	cout << a << endl;
	return 0;
}
