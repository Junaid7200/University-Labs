
#include <iostream>
#include <string>

using namespace std;

int main()
{
	string s;
	cout << "Enter the string you would like to reverse" << endl;
	getline(cin, s);

	for (int i = s.length() - 1; i >= 0; i--)
	{
		cout << s[i];
	}
}
