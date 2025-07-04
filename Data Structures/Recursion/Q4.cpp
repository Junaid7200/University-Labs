#include <iostream>
using namespace std;

long long PowerUsingRecursion(int base, int power) {
    if (power == 0) {
        return 1;
    }
    else {
        return base *= PowerUsingRecursion(base, power - 1);
    }
}

int main () {


int base;
int power;
cout << "enter the base and the power one by one" << endl;
cin >> base >> power;
cout << PowerUsingRecursion(base, power) << endl;

system("pause");


return 0;
}