#include <iostream>
using namespace std;

long long FactorialRecursion(int n) {
    if (n==1) return 1;
    else {
        return n * FactorialRecursion(n-1);
    }
}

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


int main () {

int n;
cout << "enter the number you want the factorial of: " << endl;
cin >> n;

cout << "The factorial is:"<< FactorialRecursion(n) << endl;



system("pause");
return 0;
}