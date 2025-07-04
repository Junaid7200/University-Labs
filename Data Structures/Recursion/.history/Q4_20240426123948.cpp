#include <iostream>
using namespace std;

long long PowerUsingRecursion(int base, int power) {
    if (power == 0) {
        return 1;
    }
    else {
        return base *= PowerUsingRecursion(basee, power - 1);
    }
}

int main () {





return 0;
}