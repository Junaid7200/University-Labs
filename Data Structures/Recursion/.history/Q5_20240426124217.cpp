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

int n;




return 0;
}