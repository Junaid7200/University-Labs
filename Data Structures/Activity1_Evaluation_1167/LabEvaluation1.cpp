#include <list>
#include <iostream>
#include <string>

using namespace std;


 
//question 1 : computer Configuration

class ComputerConfiguration
{
public:
	int id;
	float storageCapacity;
	string brand;

	ComputerConfiguration()
	{
		id = 0;
		storageCapacity = 4.5;
	}
	ComputerConfiguration (int ID, float SC, string b)
	{
		id = ID;
		storageCapacity = SC;
		brand = b;
	}

	int getID()
	{
		return id;
	}
	float getSpace()
	{
		return storageCapacity;
	}

	string getBrand()
	{
		return brand;
	}
	void setID(int ID)
	{
		id = ID;
	}
	void setSpace(float s)
	{
		storageCapacity = s;
	}
	void setBrand(string b)
	{
		brand = b;
	}

	void display()
	{
		cout << "the id is : " << id << "\nthe brand is : " << brand << "\nthe storage space is : " << storageCapacity << endl;
	}
};
int main()
{
    
	ComputerConfiguration c1(5, 54.6, "microsoft");
	c1.display();
	ComputerConfiguration c2;
	c2.setBrand("intel");
	c2.setID(1);
	c2.setSpace(12.6);
	c2.display();


	cout << endl << "now using a getter to show id" ;
	cout << c2.getID();

	

}
