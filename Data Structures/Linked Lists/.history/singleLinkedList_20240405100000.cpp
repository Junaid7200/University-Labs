#include <iostream>
#include <string>
#include <list>

using namespace std;

//this is the node class, in a linked list, every element is an object of the class node. the node just contains the data and the address of the next element

class node
{
public:
    int data;
    node *next;
public:
    int getData()
    {
        return data;
    }
    node *getNext()
    {
        return next;
    }
    void setData(int data)
    {
        this->data = data;
    }
    void setNext(node *n)
    {
        this->next = n;
    }
    node() {}

    node(int Data)
    {
        data = Data;
    }
    node(int Data, node *Next)
    {
        data = Data;
        next = Next;
    }
};

//the linkedlist class is used to create th actual linked list, it only contains one main data member, which represents the head of the linked list, and the head is the first element
class LinkedList
{
public:
    // remember to set the default value of the head data member to null
    node *head;//this is current location
    // the default constructor would set the head data member to null, there would be an error if you don't set it to null
    LinkedList()
    {
        head = NULL;
    }

    void print()
    {
        // just make a node pointer that you will use to begin to traverse the linked list. it will be equal to the head which would be Null intially
        // so nothing will be printed if there is no element in the linked list as the head is null
        // assuming that the head is not null, and you have used the insert method before which would have inserted an element into the list and hence head won't be empty
        // the head would be the first node, we would start with this first node and then use a while loop
        // the loop will iterate through the entire list, in a for loop we use a variable i to iterate which increments, but here we have to use the pointer
        // part of the node to move to the next node, so if we have node called current and it points to head, and then we reassign it and make it point to the
        // next data member of head which is the address of the next node, we would be able to iterate through our list
        node *current = head;
        while (current != NULL)
        {
            cout << current->getData() << " ";
            current = current->getNext();
        }
        cout << endl;
    }
    // we will take the data from the user that he wants to store in the list
    void insert(int data)
    {
        // a new node is created, the next member of this new node would intially be null,
        node *newNode = new node(data);
        newNode->setNext(NULL);
        // we check if we no elements in the list by checking if the head is empty and if we it is then we simply insert the new node into the list as the head
        if (!head)
        {
            head = newNode;
            return;
        }
        // if we have elements in the list then we iterate through the list just like in print command and we get to the last element, the last element would be pointing
        // towards nothing, it would be empty, so we make that point towards this new node instead of pointing towards nothing
        node *temp = head;
        while (temp->getNext())
        {
            temp = temp->getNext();
        }
        temp->setNext(newNode);
        
    }

    void addBetween(int prevData, int newData) {

            node *newNode = new node(newData);
        
        //in case the list is empty, make this new element the head
        if (!head) {
            head = newNode;
        }
                //if head is the element that needs to be moved then

            if (head->getData() == prevData) {
                node *temp = head;
                newNode->setNext(head);
                head = newNode;
                return;
            }


        

        //pass an exception in case the data part the user gave doesn't exist in th list
        node *prevNode = head;
        bool check = false;
        while (prevNode) {
            if (prevNode->getData() == prevData) {
                check = true;
                break;
            }
            prevNode = prevNode->getNext();
        }
        //so if we have a list 1 2 and 3. and the user said we gotta insert 4 in the location of 2 to get 1->4->2->3. 2 would be pushed ahead basically and 4 would take it's place
        //in prevnode, we got that 2 now after that above while loop


        //find the element before prevnode, as in find 1, since it was originally 1 2 and 3 and now we want 1 4 2 and 3. we would need to change the address part of 1
        //the while below will find 1. the loop traverses through the list and finds the element right before 2, which is 1. the condition is that the loop would break if 
        //prevprev is the element for which, the element after it has the data part equal to prev data which is 2. so if the element after preprev is 2 then the loop breaks
        node *prevprev = head;
        while (prevprev && prevprev->getNext()->getData() != prevData) {
            prevprev = prevprev->getNext();
    }

    newNode->setNext(prevNode);
    prevprev->setNext(newNode);


}
    // we take data from the user and then see which node has that data and delete it
    void Delete(int data)
    {
        // if there are no elements in the list then obviously delete shouldn't work
        if (!head)
        {
            cout << "No elements in the list" << endl;
            return;
        }
        // if the head, as in the first element of the list is the element the user wants to delete then simply create temp node pointer to store the head
        // and then make the next element (element 2 in this case) the head of the list (the head of the list is the first element of the list btw)
        // and the rest would remain unchanged, the rest of the addressing i mean. finally, to delete this previoius head, you can just delete temp as it is pointing
        // to the same address as the previous head element
        if (head->getData() == data)
        {
            node *temp = head;
            head = head->getNext();
            delete temp;
            return;
        }
        // lets say the user wants to delete some other element from the middle or end of the linked list, now we would need to iterate through the entire list more or less
        // we would use two conditions in our while loop to check if the next element exitst or not and if the data that the user wanted to delete exists or not, and it should be in
        // the element after current, so if current has 2 in it, then 3 should be next and that is the required data that we wanna delete basically
        // if we end up finding the data that the user entered, inside our list, the node that is right before the node that has that data would be stored in the current node pointer
        // the condition for the loop would be simple, it would keep iterating through our list until it finds the element after which there is the node that has the same data
        // as the user entered and of course as long as the next element exists. so if there is a next element and the data is not the required data,
        // we would keep iterating through the list until it finds the required node and stores the element before the required node in current
        node *current = head;
        while (current->getNext() && current->getNext()->getData() != data)
        {

            current = current->getNext();
        }
        // assuming that th while loop above works, we would find the node that contains the data we want to delete and then store the node previous to that required node in the current
        // node pointer
        // below is a simple if case, if the above while loops works till the end, it would reach the second last element and store that second last element in the current node pointer
        // and so the while loop would have iterated fully without meeting the condition of finding that data that the user entered in the list hence the data doesn't exist
        // in our list.
        if (!current->getNext())
        {
            cout << "Element not found." << endl;
            return;
        }
        // below is kinda the else case basically, so if the while loop doessss end up finding the data that the user entered and it stores the element previous to the required element
        // in the current node pointer, so if we have 2 3 4 and 5, and the user wants 3 deleted. current would be 2 and current -> next would be 3. so the element to be deleted would be
        // stored in the temp node pointer, and then we also make sure that 2 no longer points to 3, 2 needs to point to 4 not 3 as 3 will be deleted
        // so current -> next which is where the address of 3 is at this point, will be reassigned and it will have the address of 4 so the list stays consistent, finally, we can just
        // delete temp to delete 3 as we stored the address of 3 in temp before. so the final list would be 2 4 and 5 with 2 -> next pointing at 4
        node *temp = current->getNext();
        current->setNext(current->getNext()->getNext());
        delete temp;
    }

    void FindMaximum()
    {
        
        // just check if the list is empty or not
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }
        // have a variable to store the max in and have current node pointer to iterate through your list
        int dataMax = head->getData();
        node *current = head->getNext();
        // use while loop as always to iterate through the entire list until you get your null address which shows the end of the lsit
        // use current = current->next as always to move to next element of the list and keep iterating
        while (current != NULL)
        {
            // use a simple if condtion to see if the data part of the current node is larger then the int variable that intially had the first node's data
            // in it
            if (dataMax < current->getData())
            {
                dataMax = current->getData();
            }
            current = current->getNext();
        }
        cout << "Maximum value in the list: " << dataMax << endl;
    }
    // find min is practically the same as find max, just make the greater then, a less then in the if condition
    void FindMinimum()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }
        int dataMin = head->getData();
        node *current = head->getNext();
        while (current != NULL)
        {
            if (dataMin > current->getData())
            {
                dataMin = current->getData();
            }
            current = current->getNext();
        }
        cout << "Minimum value in the list: " << dataMin << endl;
    }

    // user provide the data that we need to search for in the nodes of the list
    void Search(int data)
    {
        // exception in case the list is empty
        if (!head)
        {
            cout << "List is empty." << endl;
            return;
        }
        // make a current node pointer for the while loop as always to traverse the list, also make a bool variable that would return true or false depending on if we find the
        // data that the user entered or not
        node *current = head;
        bool found = false;
        // we start iterating through our list, have a simple if case that checks the data part of each node and sees if it is equal to the data that the user entered
        // if it does exist then the cout statement is printed and the bool variable becomes true
        while (current)
        {
            if (current->getData() == data)
            {
                cout << "The search value was: " << data << " and it exists in the list." << endl;
                found = true;
                break;
            }
            current = current->getNext();
        }

        // if that above while loop does not find the value then bool remains false and the statement below is printed that the searched data was not found
        if (!found)
        {
            cout << "The searched item does not exist in the list." << endl;
        }
    }
    // take the location from the user, 0 being first location and so on just like array indexing, also take the data that user wants to insert
    void insertItemAtDesiredLocation(int location, int data)
    {
        // check if the user entered a negative index
        if (location < 0)
        {
            cout << "Invalid index entered. it must be a positive number or 0" << endl;
            return;
        }
        // check if the index that the user entered is 0, as in the new head (first element). if so then just make this new node point to the previous 
        //head and make it the new head, as it will be the first element
        node *newNode = new node(data);
        if (location == 0)
        {
            newNode->setNext(head);
            head = newNode;
            return;
        }
        // using a linked list that has 1 3 and 4 stored and assuming we want to store 2 at index 1
        // now, if the user wants to insert at some index in the middle or end etc. we would use current as usual to iterate through the entire list, we use a for loop this time
        // instead of a while loop as we would need that count variable with while loop, the for loop has the i variable built into it so that will be used to keep track of th indexes, whereas
        // in a while loop we would need a count variable to keep track of the index. the condition would be that the current does exist, as in current is not empty so there are still
        // nodes in the list to traverse, and also that the location the user entered is still to come, as our main goal is to find the element before the desired location. so if the desired
        // location is index 1 then the head (index 0) is what we need to store in our current node pointer. we subtract 1 from the location the user entered because of course
        // i am assuming that the indexing works just like array where first index is zero and not one.
        // So if we have a list 1 3 and 4. and the user says he wants to insert 2 at index 1 (second element) then location is 1 - 1, hence the loop would not even iterate as the first condition
        // would not be met as i is zero, the condition would be false as 0 < 1 - 1 returns false so we would exit this for loop and we would still have the head in our current variable
        //  the head is at index 0, the current is assigned to the head.
        // so the goal, which was to find the element just before the desired location (which was 1 in my example) is achieved as 0 is just before 1
        node *current = head;
        for (int i = 0; current && i < location - 1; i++)
        {
            current = current->getNext();
        }
        // this is a check to see in case current is, as in the element before the desired location is empty
        if (!current)
        {
            cout << "Invalid index entered." << endl;
            return;
        }
        // here current -> next is the next element from current, as in 3, so if 1 was current, then the address part of 1 would be pointing to 3,
        //  so address of 3 would be stored in current -> next
        // one thing to note is that here, we are are reassiging the addresss part of the nodes, so we are making our new node, at index 1, point to the previous index 1 which had
        // the value 3, so the address part of our new node would now point to 3, given that the new node was 2. it would now be like 2->3, where 2 is the new node and 3 was the node
        // at the desired location before, so the address pointing is consistent. but now the head has to point towards our new node, originally it would be pointing towards 3 of course
        // as 3 was at index 1 before.
        newNode->setNext(current->getNext());
        // below, current -> next is the address part of the node that is in current variable, and current in our example is at index 0 (so its the head, as our for loop didn't need to iterate),
        //  we reassign its addresss part to point towards our new node. current itself is node 0, so the node pointing would be 1->2 and so on, 1 and 2 are values here, not node indexes
        // and the address part of current is pointing towards index 1, and index 1 is where we wanted to store the new node
        current->setNext(newNode);
    }
    
    // This function swaps the positions of two nodes in the linked list based on their data values.
    //user provides the data parts of the nodes and we find the nodes and swap their location
    void swapLocation(int dataPrev, int dataNext) {
        //exception if the user entered the same value for both nodes
        if (dataPrev == dataNext) {
            cout << "The provided values are the same. Please enter different numbers." << endl;
        return;
        }
        //we make two node pointer and initalize one to null, the other to the head so we can use it in while loop to go through the list. our goal is to find the element before previous
        //node and next node. lets say we have a list, 1 2 3 and 4. and the user wants to swap 2 and 3. so then we gotta find the nodes behind these respectively to 
        //then make the addresses consistent. so basically we gotta find 1 and 2 and make them point towards the correct node
        node *prevPrev = NULL, *currPrev = head;
        //the loop keeps going until currentPrev is not null (current prev would be the head node in first iteration), and also until the data of the currentPrev node is not the data
        //that the user entered, so like in our example, the data shouldnt be 2 here otherwise the loop will break.
        while (currPrev && currPrev->getData() != dataPrev) {
            //prevprev needs to store 1, or the element before the first required value, so in the first iteration, prev prev would store the head wihich is 1 and which is what
            //is needed since 1 is right before 2 which is the required node. so prev prev would store that in it and current prev would have the head in it as well
            prevPrev = currPrev;
            //now in the line below, we change the current prev, it had the head in it before, we will reassign it and it will now have the element after the head. i.e. the required
            //element, whicih is 2. so 2 will be stored in current prev and ofcourse this is used just like we used it before to iterate through the list just like we did
            //in the above while loops, but we will use it later too
            currPrev = currPrev->getNext();
        }

        //so the block of code below does the exact same thing but for next node instead of prev node, so now we find the node before the next node, as in the node before 3
        //which would be 2
        node *prevNext = NULL, *currNext = head;
        //same loop condition as before in order to find the element right before the next node. 
        while (currNext && currNext->getData() != dataNext) {
            //prevnext is the variable where we need to store the element before the next node, basically 2. so in first iteration, current next is the head which is 1
            //it would iterate and prev next would store the head, then in second iteration current next would become 2, as in the element after head and that would be reassigned
            //to prev next as well so now prev next is 2. now for the thired iteration, current next is 3 and 3 is the value the user entered so the loop would break and the lines
            //inside the loop would not be executed and the final value in prev next would remain as 2, which is the element right before 3, which was the required element
            prevNext = currNext;
            //this is again the iteration logic where the current variables keeps going ahead and so on until the loop ends. here the loop ended with the final value of currnext as
            //3, and the final value of prevNext as 2
            currNext = currNext->getNext();
        }

        //prevPrev: Node with data 1
        //currPrev: Node with data 2
        //prevNext: Node with data 2
        //currNext: Node with data 3


        //an exceptionn to check in case the 2 elements the user wants dont exist
        if (!currPrev || !currNext) {
            cout << "One of the elements that you entered do not exist " << endl;
            return;
        }
        //exception to see if the element before current prev which is the first element that the user enetered is empty or not, if it is not empty then the address part of that node
        //should point to the currnext node which is the second value the user entered. basically, 1 was pointing to 2 before but now we swapped the places of 2 and 3 so now
        //1 must point to 3 and not 2. before it was like 1->2->3->4. now it should be like 1->3->2->4
        if (prevPrev) {
            prevPrev->setNext(currNext);
        }
        //if there is no previous element before the currprev which is the first element the user entered. then ofcourse the current next would be the head by default as there is no
        //element before it. like, if you had 1 2 3 and 4 and you needed to swap 1 and 4. there would be no element before 1 so 1 itself is the head, it needs to be swapped with 4
        //and then 4 would be the head
        else {
            head = currNext;
        } 
        //the above if case was for the first element the user entered, this is the same but for the second element the user entered. so the element right before 3 needs to point
        //at the element right after 3 now, as in, 2 needs to point towards 4 now, here, the if condition would execute and make 2 point at 2, as in point at itself. this is because
        //in our example, 2 and 3 are next to each other, if there was an element between them then the if case below would not make it point to itself.
        if (prevNext) {
            //so here current prev is 2, the address part of current prev will affectively start pointing to itself after the line below is executed as current prev is also 2
            prevNext->setNext(currPrev);
        } 
        else {
            head = currPrev;
        } 
        //here we will swap the addresses for the swapped elements. now current prev is 2 and it is, as mentioned above, pointing to itself so current prev -> next has the address
        //of 2 as well. so now temp node pointer has 2 as well. in the next line, current prev -> next, which is 2, is reassigned and it now has the address of the element after
        //currnext which would be 4, as currNext is 3 and currNext -> next would give us 4, so finally, our 2 is pointing towards 4 now which is correct. finally, in the 3rd
        //line of code, we make sure that 3, which is in currnext, is pointing towards temp which has 2 stored in it, so 3 would point towards 2 now achieving 1->3->2->4
        node* temp = currPrev->getNext();
        currPrev->setNext(currNext->getNext());
        currNext->setNext(temp);
    }

//We will be sorting the linked list in ascending order, we wont change the nodes at all like we did in swap, we will directly swap the data part of each node to sort it
    void sort() {
        //exception if the list is empty or has only one element
        if (!head || !(head->getNext())) return;
        //make the current node pointer as usual to traverse the linked list, set it to the head
        node *current = head;
        //use a while loop to traverse the list
        while (current) {
            //have a node pointer that declares every time the loop iterates, this node represents the element after the current element, so if head is current then this is
            //the element after current. say we have a list 4 5 3 and 1. head is 4 and nextNode is 5
            node* nextNode = current->getNext();
            //this is a second while loop which only executes if there is an element after our current node, basically it wont execute if we dont have a node after the current node
            while (nextNode) {
                //the if condition is very basic, it just checks which value is greater, for instance in our example, it compares 4 with 5, so 4 > 5 which is false so the inner code
                //woud be skipped, the inner while loop would executes for all values of nextNode, so basically it would compare 4 to 5, then 4 to 3, then 4 to 1, and then control will
                //flow back to the outer while loop. so lets say we are on the second iteration of the inner while loop and we get 4 > 3 comparison which is true. now in this case
                //the inner block of code of the if statement will be executed and the location of the data part of the nodes would be swapped, so 3 would take the position of 4. in this
                //way, we would keep changing the data part of the nodes. so we get 3 in the place of 4 and we got some thing like 3 5 4 1. now there will be another iteration of the
                // inner while loop and we will have 3 > 1 and then again the condition would be met and we would get 1 5 4 3. and after this we would move back to the outer while loop
                //and then current would become the second element and we would get 5 > 4 and 4 would become the second element and and we get 1 4 5 3 and then we get 4 > 3 whichi is
                //also true so we get 1 3 5 4 and then we go back to the outer while loop and the sequence is once again repeated to finally get 1 3 4 5.
                if (current->getData() > nextNode->getData()) {
                    int temp = current->getData();
                    current->setData(nextNode->getData());
                    nextNode->setData(temp);
                }
                //this is for the inner while loop to move the next node so the inner while loop executes multiple times for each iteration of the outer loop.
                nextNode = nextNode->getNext();
            }
            //this is for the outer while loop and is just like the methods above when we wanna traverse the list
            current = current->getNext();
        }
    }
    // void Sorting(){
    //     node* current = head;
    //     while(current){
    //         node* nextnode = current->getNext();
    //         while(nextnode){
    //             if(current->getData() >nextnode->getData()){
    //                 int temp = current->getData();
    //                 current->setData(nextnode->getData());
    //                 current->setData(temp);
    //             }
    //             nextnode = nextnode->getNext();
    //         }
    //         current=current->getNext();
    //     }
    // }

//this is the same as the insert method but it also calls the sort method at the end
    void insertInsortedList(int data, LinkedList list)
    {
        node *newNode = new node(data);
        newNode->setNext(NULL);
        
        if (!head)
        {
            head = newNode;
            return;
        }
        
        node *temp = head;
        while (temp->getNext())
        {
            temp = temp->getNext();
        }
        temp->setNext(newNode);

        list.sort();
    }

	void ReverseList()
	{
		node* prev = nullptr; // using a prev pointer to get a reverssal from the linked list
		node* current = head; //current pointer for having a node to be reversed with
		node* next = nullptr; //same with the next node pointer

		while (current != nullptr)
		{
            //if we got 1 2 and 3 then
			next = current->getNext();//next is now 2
			current->setNext(prev); //now current points to prev, which is null in first iteration. meaning 1 is pointing to null now since current is head, in the next iteration
            //current would be 2 and it would point to 1 and then after that current would be 3 and it would point to 2
			prev = current; //prev is now 1, which was current, as in head
			current = next; //current is now 2, which was next
            //basically, current wil be 2 and then before current was one and we made 1 point to null using setNext. then in next iteration we made 2 point to 1 and so on again
            //and again to get 3->2->1
		}

		head = prev; //now the end node is our head and the list is reversed
	}
bool IsPalindrome() 
{
    if (head == nullptr || head->getNext() == nullptr) 
    {
        return true;  // An empty list or a list with only one node is considered a palindrome so yeah
    }
    
    node* current = head;
    int count = 0;

    // Count the number of nodes in the linked list to make an array of that size
    while (current != nullptr) {
        current = current->getNext();
        count++;
    }

    // Allocate an array to store the values of the linked list
    int* array = new int[count];

    // Reset current pointer to the head of the linked list
    current = head;
    
    // Populate the array with the values from the linked list
    for (int i = 0; i < count; i++) {
        array[i] = current->getData();
        current = current->getNext();
    }

    // palindrome checking, done this many times before
    int left = 0;
    int right = count - 1;

    while (left < right) {
        if (array[left] != array[right]) {
            delete[] array; // Free dynamically allocated memory
            return false;
        }
        else {
            left++;
            right--;
        }
    }

    delete[] array; // Free dynamically allocated memory
    return true;
}

};



int main()
{

    LinkedList listingOne = LinkedList();
cout << "Created an object of the list and then inserting 1, 2, 3, 4 and 5 into this new list." << endl;
    listingOne.insert(1);
    listingOne.insert(2);
    listingOne.insert(3);
    listingOne.insert(4);
    listingOne.insert(5);
    cout << "The list is: " << endl;
    listingOne.print();
    cout<< "Inserting 8 in the place of 4 using ADDBETWEEN" << endl;
    listingOne.addBetween(4, 8);
    listingOne.print();
    cout << "deleting 8 from the list " << endl;
    listingOne.Delete(8);
    listingOne.print();
    listingOne.FindMaximum();
    listingOne.FindMinimum();
    cout << "Searching for 1 in the linked list" << endl;
    listingOne.Search(1);
    cout << "Inserting 9 at index 3, so the 4th element should be 9" << endl;
    listingOne.insertItemAtDesiredLocation(3, 9);
    listingOne.print();
    cout << "swapping 2 and 3 so 3 takes the position of 2" << endl;
    listingOne.swapLocation(2, 3);
    listingOne.print();
    cout << "Inserting 10 in a sorted linked list" << endl;
    listingOne.insertInsortedList(10, listingOne);
    listingOne.print();
    cout << "Sorting the list once again" << endl;
    listingOne.sorting();
    listingOne.print();
    //listingOne.print();
    //listingOne.ReverseList();
    // bool check = listingOne.IsPalindrome();
    // if (check) {
    //     cout << "yes" << endl;
    // }
    // else {
    //     cout << "no" << endl;
    // }
    // listingOne.print();

    // cout << "Now sorting the list in ascending order." << endl;
    // listingOne.sort();
    // listingOne.print();
    // cout << "Now deleting 4 from the list" << endl;
    // listingOne.Delete(4);
    // listingOne.print();
    // cout << "Now inserting 4 back into the list again and keeping it sorted in ascending order after insertion." << endl;
    // listingOne.insertInsortedList(4, listingOne);
    // listingOne.print();
    // cout << "Now swapping the location of 4 and 1 in the list so it would go from 1 3 4 5 to 4 3 1 5" << endl;
    // listingOne.swapLocation(4, 1);
    // listingOne.print();
    // listingOne.FindMaximum();
    // listingOne.FindMinimum();
    // cout << "Searching for 3 in the list" << endl;
    // listingOne.Search(3);
    // cout << "Now inserting the value 8 at index 2, which would be the 3rd element of the list" << endl;
    // listingOne.insertItemAtDesiredLocation(2, 8);
    // listingOne.print();
    system("pause");
    int r;
    cin >> r;

    return 0;
}


