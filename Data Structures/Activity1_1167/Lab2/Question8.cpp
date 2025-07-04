
#include <iostream>


using namespace std;

void revString(string& s) {
    int n = s.size();
    for (int i = 0; i < n / 2; i++) {
        char temp = s[i];
        s[i] = s[n - i - 1];
        s[n - i - 1] = temp;
    }
}

int main()
{
	string s = "helloWorld";
	revString(s);
    cout << s;

	return 0;

}
