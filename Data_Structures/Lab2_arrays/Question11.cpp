
#include <iostream>


using namespace std;


int main()
{
	string s1;
	string s2;
	string s3;
	cout << "Enter the name of the 3 students" << endl;
	cin >> s1 >> s2 >> s3;

	string* array[3];


	array[0] = &s1;
	array[1] = &s2;
	array[2] = &s3;

	for (int i = 0; i < 3; i++)
	{
		cout << *array[i] << endl;
	}

}
