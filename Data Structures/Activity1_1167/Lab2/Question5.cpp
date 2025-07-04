
#include <iostream>

using namespace std;


class Person
{
public:
	int age;
	string CNIC;

	Person(){};

	Person(int age, string CNIC)
	{
		this->age = age;
		this->CNIC = CNIC;
	}

	int getAge()
	{
		return age;
	}
	string getCNIC()
	{
		return CNIC;
	}

	void setAGE(int Age)
	{
		while (true)
		{
			if (Age <= 0 || Age > 130)
			{
				cout << "Please enter an age that is between 0 and 130" << endl;
				cout << "Enter the age" << endl;
				cin >> Age;
			}
			else
			{
				age = Age;
				break;
			}
		}
	}


	void setCNIC(string cnic)
	{
		bool check = true;
		while (check)
		{
			if (cnic.length() > 13)
			{
				cout << "Please enter a cnic that has less then 13 digits" << endl;
				cout << "Enter the cnic" << endl;
				cin >> cnic;
			}
			else
			{
				CNIC = cnic;
				break;
			}
		}

	}

	void print()
	{
		cout << "The age is : " << age << " and the CNIC is : " << CNIC << endl;
	}
};
int main()
{

	int age;
	string cnic;

	cout << "Enter the age: ";
	cin >> age;

	


	Person person;
	person.setAGE(age);

	cout << "Enter the CNIC: ";
	cin >> cnic;
	person.setCNIC(cnic);
	person.print();


    
}
