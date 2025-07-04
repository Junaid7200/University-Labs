
#include <iostream>
#include <string>

using namespace std;

int main()
{
	string s;
	cout << "Enter the string whose words you want to count" << endl;
	getline(cin, s);


	int wordcount = 1;
	for (int i = 0; i < s.length(); i++)
	{
		if (s[i] == ' ')
		{
			wordcount++;
		}
		
	}

	if (s.empty())
	{
		wordcount = 0;
		}
	cout << wordcount;


}
