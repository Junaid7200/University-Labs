#include <iostream>
using namespace std;

long long SumUsingRecursion(long long n) {
    if ( n == 0 ) return n;
    else {
        return n + SumUsingRecursion(n-1);
    }
}

int main () {

cout << SumUsingRecursion(10) << endl;



return 0;
}