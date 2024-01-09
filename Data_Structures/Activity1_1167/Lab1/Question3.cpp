#include <iostream>

using namespace std;


int main()
{
	//QUESTION 3

	int number;
	int sum = 0;

	
	cout << "Enter an integer: ";
	cin >> number;


	int count = 0;
	

	cout << "Individual digits: ";
	while (number != 0) {
		int digit = number % 10;
		cout << digit << " ";
		count++;
		sum += digit;
		number /= 10;
	}


	
	//int const yo = count;	
	int*  array = new int[count];



	for (int i = 0; i < count; i++)
	{
		int digit = number % 10;
		number /= 10;
		array[i] = digit;
	}

	cout << endl << "\t total " << sum << endl;


}

