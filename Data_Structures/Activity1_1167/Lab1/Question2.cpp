#include <iostream>

using namespace std;

int main()
{


    //QUESTION 2

       int c;
       cout << "Enter a 3 digit number";
       cin >> c;

       int one = c % 10;//3 in 349
       int two = (c % 100) - one;
       int three = c / 100;
       two += three;

       cout << one << two;

}
