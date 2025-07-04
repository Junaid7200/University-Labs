
#include <iostream>

using namespace std;


class Person
{
public:
	int age;
	long long CNIC;

	Person(int age, long long CNIC)
	{
		this->age = age;
		this->CNIC = CNIC;
	}


	void print()
	{
		cout << "The age is : " << age << " and the CNIC is : " << CNIC << endl;
	}
};
int main()
{

	Person p(18, 3310241299215);

	p.print();
    
}
