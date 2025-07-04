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


cout << PowerUsingRecursion(3, 2);


return 0;
}