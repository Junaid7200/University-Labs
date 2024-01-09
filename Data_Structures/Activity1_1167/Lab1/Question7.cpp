
#include <iostream>


using namespace std;


int calculateFactorial(int num, int &factorial)
{
	if (num == 0)
	{
		return factorial;
	}
	else
	{
		factorial *= num;
		int newNum = num - 1;
		return calculateFactorial(newNum, factorial);
	}
}
int main()
{
	int factorial = 1;
	int num;
	cout << "Enter the number whose factorial you would like to know";
	cin >> num;
	cout << "the factorial is : " << calculateFactorial(num, factorial);
}
