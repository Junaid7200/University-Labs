#include <iostream>
using namespace std;

long long SumOfDigit(long long n) {
if ( n == 0) return 0;
else {
    long long sum = 0;
    for (int i = 0; i <= n; i++) {
        sum += i;
    }
    return sum;
}
}

int main () {

cout << SumOfDigit(10);



return 0;
}