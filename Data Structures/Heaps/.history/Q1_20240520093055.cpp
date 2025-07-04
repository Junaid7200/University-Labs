#include <iostream>
using namespace std;
class heap{
    public:
    int arr[100];
    int size;

    heap(){
        arr[0] = -1;
        size = 0;
    }

    void InsertForMinHeap(int val){
        size = size + 1;
        int index = size;
        arr[index] = val;
        while (index > 1){
            int parent = index/2;
            if(arr[parent] > arr[index]){
                swap(arr[parent], arr[index]);
                index = parent;
            }
            else{
                return;
            }
        }
        
    }

    void Print(){
        for(int i=1; i<=size; i++){
            cout<<arr[i]<<" ";
        }
        cout<<endl;
    }

};
int main(){
    heap h;
    h.InsertForMinHeap(50);
    h.InsertForMinHeap(55);
    h.InsertForMinHeap(53);
    h.InsertForMinHeap(52);
    h.InsertForMinHeap(54);
    h.Print();

    return 0;
}