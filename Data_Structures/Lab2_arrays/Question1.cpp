#include <list>
#include <iostream>

using namespace std;



int GetChoice()
{
	int choice = 5;
	cout << "enter 1 for square, 2 for rectangle and 3 for circle" << endl;
	cin >> choice;
	return choice;
}

void calculateArea(int choice)
{
	const float pi = 3.14;
	float radias = 15.20;
	float length = 10;
	float width = 20;

	if ( choice == 1)
	{
		cout << "the area of the square is : " <<radias * radias ;
	}
	else if(choice == 2)
	{
		cout << "the area of the circle is : " << pi * radias * radias;
	}
	else if(choice == 3)
	{
		cout << "the area of the rectangle is : " << length * width;
	}

}

int main()
{
	calculateArea(GetChoice());

	cout << endl;

	

}
