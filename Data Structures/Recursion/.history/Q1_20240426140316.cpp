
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


int main () {

int n;
cout << "enter the number you want the factorial of: " << endl;
cin >> n;

cout << "The factorial is:"<< CalculateFactorial(n) << endl;



system("pause");
return 0;
}