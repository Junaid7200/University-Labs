

#include <iostream>



using namespace std;

int Sum(int a, int b, int* sum)
{
	return *sum = a + b;
}

int main()
{
	int a = 5; int b = 7; int sum = 0;

	cout << Sum(a, b, &sum);

}
