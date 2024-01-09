
#include <iostream>
using namespace std;

int GetUpperLimit()
{
	int limit;
	bool check = true;
	while(check)
	{
		int c;
		cout << "Please Press 1 to enter the upper limit or press 0 to close the program" << endl;
		cin >> c;
		if(c == 1)
		{
			cout << "Please enter the upper limit";
			cin >> limit;
			return limit;
		}
		else
		{
			cout << "The Program has ended" << endl;
			return 0;
			
		}
	}
}
int SumOfEven(int limit)
{
	int sum = 0;
	for (int i = 0; i < limit; i++)
	{
		if (i%2 == 0)
		{
			sum += i;
		}
	}
	return sum;
}

int main()
{
	cout<< "The Sum of all the even number withing the prescribed limit is : "<<SumOfEven(GetUpperLimit());
}
