#include <iostream>
using namespace std;

void FibonacciSequence(int n, int result[]) {
result[0] = 0;
result[1] = 1;
for (int i = 2; i < n; i++) {
    result[i] = result[i - 1] + result[i - 2];
    }
}

long long FibonacciUsingRecursion(int n) {
    if (n <= 1) return n;
    else {
        return FibonacciUsingRecursion(n-1) + FibonacciUsingRecursion(n-2);
        
    }
}

int main () {

int n;
cout << "How many digits of the fib sequence do you want?" << endl;
cin >> n;
int* array = new int();

FibonacciSequence(n, array);
cout << "Fib series using repetition is: " << endl;
for (int i = 0; i < n; i++) {

    cout << array[i] << endl;
}

cout << "Fib series using recursion is: " << endl;

for (int i = 0; i < n; i++) {
    cout << FibonacciUsingRecursion(i) << endl;
}



system("pause");
return 0;
}