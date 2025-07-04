#include <iostream>
using namespace std;

long long FactorialRecursion(int n) {
    if (n==1) return 1;
    else {
        return n * FactorialRecursion(n-1);
    }
}

int main () {

int n;

cout << FactorialRecursion(5);




return 0;
}