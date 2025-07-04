#include <iostream>
using namespace std;

void FibonacciSequence(int n, int result[]) {
result[0] = 0;
result[1] = 1;
for (int i = 2; i < n; i++) {
    result[i] = result[i - 1] + result[i - 2];
    }
}

int main () {

int n = 10;
cout << "How many digits of the fib sequence do you want?" << endl;
cin >> n;
int* array = new int();
// array[n];

FibonacciSequence(n, array);

for (int i = 0; i < 10; i++) {

    cout << array[i] << endl;
}



return 0;
}