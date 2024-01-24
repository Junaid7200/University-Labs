
#include <iostream>

using namespace std;


void countEven(int* array, int size)
{
	int count = 0;

	for (int i = 0; i < size; i++)
	{
		if (array[i] % 2 == 0)
		{
			count++;
		}

	}
	cout << "the number of even numbers in the array is : " << count << endl;
}


int main()
{

	int size;

	cout << "Enter the size of the array" << endl;
	cin >> size;


	int* array = new int[size];



	for (int i = 0; i < size; i++)
	{
		cout << "enter number : " << endl;
		cin >> array[i];
	}


	countEven(array, size);

}
