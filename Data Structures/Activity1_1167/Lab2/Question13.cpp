
#include <iostream>


using namespace std;

const float pi = 3.14;

float calculate(float* area, float radius)
{
	//circle
	*area = pi * radius * radius;
	return *area;

}
int calculate(float* area, int length)
{
	//square
	*area = length * length;
	return *area;
}
float calculate(float* area, float length, float width)
{
	//rectangle
	*area = length * width;
	return *area;

}

int main()
{
	float radius;
	int length;
	float width;
	float area;
	cout << "Enter the radius, length and width = ";
	cin >> radius >> length >> width;

	calculate(&area, radius);
	cout << endl << "The area of the circle with radius " << radius << " is " << area;

	calculate(&area, length);
	cout << endl << "The area of the square with length " << length << " is " << area;

	calculate(&area, length, width);
	cout << endl << "The area of the rectangle with length " << length << " and width " << width << " is " << area;
	


	return 0;
}
