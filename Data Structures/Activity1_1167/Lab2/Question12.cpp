
#include <iostream>


using namespace std;


void display(const int* val)
{
	cout << "num is : " << *val;
}
int main()
{
	int val = 12;
	display(&val);
}
