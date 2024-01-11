//use bubble sort to sort the array in ascending order
#include <iostream>


using namespace std;


int main()
{
    int array[10];

    for (int i = 0; i < 10; i++)
    {
        cout << "Enter the " << i + 1 << " digit" << endl;
        cin >> array[i];
    }


    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9 - i; j++) 
        {
            if (array[j] > array[j + 1]) 
            {
                
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < 10; i++)
    {
        cout << array[i] << endl;
    }
}
