//RaiseToPower

#include <iostream>
using namespace std;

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


cout << RaiseToPower(3, 2);
system("pause");

return 0;
}