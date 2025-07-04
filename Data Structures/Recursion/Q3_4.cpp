//RaiseToPower

#include <iostream>
using namespace std;

long long RaiseToPower(int base, int power) {
    if(power == 0) return 1;
    else {
        long long result = 1;
        for (int i = 0; i < power; i++) {
            result *= base;
        }
        return result;
    }
    return 0;
    
}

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
cout << "The result through repetition is: "<< RaiseToPower(base, power) << endl;
cout << "The result through recursion is: "<< PowerUsingRecursion(base, power) << endl;

system("pause");
return 0;
}