
#include <iostream>


using namespace std;


int findMinimum(int* array, int size)
{
	int min = *array;

	for (int i = 0; i < size; i++)
	{
		if (*(array + i) < min) {
			min = *(array + i);
		}
	}
	return min;
}
int main()
{
	int size;
	cout << "Enter the size of the array" << endl;
	cin >> size;

	int* array = new int[size];

	for (int i = 0; i < size; i++)
	{
		cout << "digit " << i + 1 << endl;
		cin >> array[i];
	}

	cout << findMinimum(array, size);





}
