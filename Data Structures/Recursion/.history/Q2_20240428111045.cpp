#include <iostream>
using namespace std;

long long FactorialRecursion(int n) {
    if (n==1) return 1;
    else {
        return n * FactorialRecursion(n-1);
    }
}




int main () {

int n;
cout << "enter the number you want the factorial of: " << endl;
cin >> n;

cout << "The factorial is:"<< FactorialRecursion(n) << endl;



system("pause");
return 0;
}