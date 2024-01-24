
#include <iostream>

using namespace std;

void swap(int* a, int* b)
{
	*a = *a + *b;
	*b = *a - *b;
	*a = *a - *b;

	cout << "num 1 is : " << *a << endl;
	cout << "num 2 is : " << *b << endl;

}

int main()
{
	int a;
	int b;

	cout << "Enter the numbers" << endl;
	cin >> a >> b;


	swap(&a, &b);



}