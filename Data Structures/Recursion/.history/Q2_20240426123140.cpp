#include <iostream>
using namespace std;

long long FactorialRecursion(int n) {
    if (n==1) return 1;
    else {
        return n * FactorialRecursion(n-1);
    }
}

int main () {

cout << FactorialRecursion(10);




return 0;
}