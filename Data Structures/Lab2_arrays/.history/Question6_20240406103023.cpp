
#include <iostream>


using namespace std;

class Distance
{
public:
	int feet;
	float inches;

	Distance() {}

	int getFeet()
	{
		return feet;
	}
	float getInches()
	{
		return inches;
	}
	void set(int f, float i)
	{
		feet = f;
		inches = i;
	}
	void disp()
	{
		cout << feet << endl << inches << endl;
	}

	Distance add(Distance d1, Distance d2)
	{
		Distance total;
		total.feet = d1.getFeet() + d2.getFeet();
		total.inches = d1.getInches() + d2.getInches();
		return total;
	}
  };


  bool isPalindrome(string str) {
  int left = 0;
  int right = str.length() - 1;
  while (left < right) {
  if (str[left] != str[right]) {
  return false; // Not a palindrome
  }
  left++;
  right--;
  }
  return true;
  }

int main()
{

	Distance d1;
	Distance d2;
	Distance d3;

	d1.set(5, 4);
	d2.set(4, 3);
	d3 = d3.add(d1, d2);

	d1.disp();
	d2.disp();
	d3.disp();



}
