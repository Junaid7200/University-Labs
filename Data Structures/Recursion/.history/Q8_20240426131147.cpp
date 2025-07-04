#include <iostream>
using namespace std;

long long SumUsingRecursioin(long long n) {
    if ( n == 0 ) return n;
    else {
        return n + SumUsingRecursioin(n-1);
    }
}

int main () {





return 0;
}