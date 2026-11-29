//Lab 2 — Compute Factorial Using an Explicit Stack (No Recursion)
//Given a non-negative integer n, write a program to compute its factorial (n!) using an explicit stack data structure (without using recursion).
#include <iostream>
#include <cassert>
using namespace std;

class StackNode
    {
    public:
        int data;
        StackNode* prev;

        StackNode(int d)
        {
            data = d;
            prev = nullptr;
        }
    };

class Stack
{
    StackNode* head = nullptr;
public:

    Stack () = default;
    Stack(const Stack& org)
    {
        if (org.head != nullptr){

        //first node
        head = new StackNode(org.head->data);

        //pointer to after head in org
        StackNode* currentSource = org.head->prev;

        //pointer to head in copy
        StackNode* currentDest = head;

        while (currentSource != nullptr)
        {
            //create the new node in prev
            currentDest->prev = new StackNode(currentSource->data);
            //move copy to prev
            currentDest = currentDest->prev;
            //move org to prev
            currentSource = currentSource->prev;
        }
        }
    }

    // Copy assignment operator (Deep Copy)
    Stack& operator=(const Stack& s)
    {
        Stack temp(s);

        // Swap the heads
        StackNode* tempHead = head;
        head = temp.head;
        temp.head = tempHead;

        return *this;
    }

    // Push at head
    void push(int data)
    {
        StackNode* newNode = new StackNode(data);

        newNode->prev = head;
        head = newNode;
    }

    // Pop from head
    bool pop(int& data)
    {
        if (head == nullptr)
            return false;

        data = head->data;

        StackNode* toPop = head;
        head = head->prev;

        delete toPop;

        return true;
    }

    // Clear all nodes
    void clear()
    {
        while (head != nullptr)
        {
            StackNode* toDelete = head;
            head = head->prev;
            delete toDelete;
        }
    }

    // Destructor
    ~Stack()
    {
        clear();
    }
};

int factorial(int n)
{
    if (n < 0)
        return -1; // Factorial is not defined for negative integers

    Stack s;
    for (int i = 1; i <= n; i++)
        s.push(i);

    int value = 1;
    int data;

    while (s.pop(data))
        value *= data;

    return value;
}

int main()
{
    cout << "5 factorial is: " << factorial(5) << endl;

    return 0;
}
