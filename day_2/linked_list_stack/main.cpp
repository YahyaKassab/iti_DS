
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

    Stack() = default;

    Stack(const Stack& org)
    {
        if (org.head != nullptr) {
            head = new StackNode(org.head->data);

            StackNode* currentSource = org.head->prev;
            StackNode* currentDest = head;

            while (currentSource != nullptr)
            {
                currentDest->prev = new StackNode(currentSource->data);
                currentDest = currentDest->prev;
                currentSource = currentSource->prev;
            }
        }
    }

    Stack& operator=(const Stack& s)
    {
        if (this == &s)
            return *this;

        Stack temp(s);

        StackNode* tempHead = head;
        head = temp.head;
        temp.head = tempHead;

        return *this;
    }

    void push(int data)
    {
        StackNode* newNode = new StackNode(data);

        newNode->prev = head;
        head = newNode;
    }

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

    bool empty()
{
    return head == nullptr;
}
    void clear()
    {
        while (head != nullptr)
        {
            StackNode* toDelete = head;
            head = head->prev;
            delete toDelete;
        }
    }

    ~Stack()
    {
        clear();
    }
};

// Queue using two Stacks
class Queue
{
    Stack stack1;
    Stack stack2;

public:

    // Insert element
    void enqueue(int data)
    {
        stack1.push(data);
    }

    // Remove element
bool dequeue(int& data)
{
    // Transfer elements only when stack2 is empty
    if (stack2.empty()) {
        while (stack1.pop(data))
            stack2.push(data);
    }

    return stack2.pop(data);
}
    bool empty()
{
    return stack1.empty() && stack2.empty();
}
};

int main()
{
    Queue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);

    int data = 0;

    while (q.dequeue(data))
    {
        cout << data << endl;
    }

    return 0;
}
