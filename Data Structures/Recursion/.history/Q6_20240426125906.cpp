#include <iostream>
using namespace std;

long long FibonacciUsingRecursion(int n) {
    if (n <= 1) return n;
    else {
        return FibonacciUsingRecursion(n-1) + FibonacciUsingRecursion(n-2);
        
    }
}

int main () {

// int n;
// cout << "upto how many digits till you want the fib printed" << endl;
// cin >> n;
for (int i = 0; i < 10; i++) {
    cout << FibonacciUsingRecursion(i) << endl;
}


return 0;
}