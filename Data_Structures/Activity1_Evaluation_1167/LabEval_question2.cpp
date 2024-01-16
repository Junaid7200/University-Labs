
#include <iostream>
//question 2
using namespace std;


//Extras
int calculateSum(int array[])
{
	int sum = array[0];

	for (int i = 0; i < 4; i++ )
	{
		sum += (array[i + 1]);
	}

	return sum;
}





//method with pointer array parameter
int calculateSumPtr(int* array[])
{
	int sum = *(array[0]);

	for (int i = 0; i < 4; i++)
	{
		sum += *(array[i + 1]);
	}

	return sum;
}

void display(int sum)
{
	cout << "the sum of the elements in the array is : " << sum << endl;
}

int main()
{

	int array[5] = { 1, 2, 3, 4, 5 };
	int* ptr_array[5];

	for (int i = 0; i < 5; i++)
	{
		ptr_array[i] = &(array[i]);
	}

	int yo = calculateSumPtr(ptr_array);
	display(yo);
	cout << endl;


	//int sum = calculateSum(array);

	//display(sum);



	//int* ptr = new int[5];
	//ptr[0] = 1;
	//ptr[1] = 1;
	//ptr[2] = 1;
	//ptr[3] = 1;
	//ptr[4] = 1;


	//cout << calculateSumPtr(&ptr);

	/*display(sumPtr);*/
	return 0;
}
