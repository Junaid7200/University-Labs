
#include <iostream>
using namespace std;

long long CalculateFactorial(int n) {
if (n == 0) {
return 1;
}
long long result = 1;
for (int i = 2; i <= n; i++) {
result *= i;
}
return result;
}


void fibonacci(int n, int result[]) {
result[0] = 0;
result[1] = 1;
for (int i = 2; i < n; i++) {
    result[i] = result[i - 1] + result[i - 2];
    }
}
int main () {





return 0;
}