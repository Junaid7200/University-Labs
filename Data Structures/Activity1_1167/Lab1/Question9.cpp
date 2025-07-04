
#include <iostream>

using namespace std;

int main()
{
    int guesses = 5;
    int score = 0;
    char alpha = 'j';
    char guessAlpha;

    while(guesses != 0)
    {
        cout << "Guess the alphabet" << endl;
        cin >> guessAlpha;
        if (guessAlpha == 'j' || guessAlpha == 'J')
        {
            if (guesses == 5) 
            {
            cout << "Score : 10000" << endl;
            break;
            }
            else if (guesses == 4)
            {
                cout << "Score : 8000" << endl;
                break;
            }
            else if (guesses == 3)
            {
                cout << "Score : 6000" << endl;
                break;
            }
            else if (guesses == 2)
            {
                cout << "Score : 4000" << endl;
                break;
            }
            else if (guesses == 1)
            {
                cout << "Score : 2000" << endl;
                break;
            }
        }
        else
        {
            guesses -= 1;
            cout << "You did not guess correctly. you have " << guesses << " left" << endl;
        }
    }
}
