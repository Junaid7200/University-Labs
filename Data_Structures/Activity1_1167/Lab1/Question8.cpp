
#include <iostream>

using namespace std;


int main()
{
    int number;
    int multiplier;
    cout << "Please enter the number whose table you would like to generate" << endl;
    cin >> number;
    cout << "Please enter up to what multiplier you would like to take this table" << endl;
    cin >> multiplier;


    for (int i = 1; i <= multiplier; i++)
    {
        cout << number << " X " << i << " = " << i * number << endl;
    }


}
