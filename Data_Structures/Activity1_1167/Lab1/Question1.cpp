#include <iostream>

using namespace std;

int main()
{


//Question 1

	int a;
	int b;
   cout << "Enter number one";
   cin >> a;
   cout << "Enter number two";
   cin >> b;

   int temp = a;
   a = b;
   b = temp;

   cout << "Number One " << a << endl;
   cout << "Number Two " << b << endl;



}
