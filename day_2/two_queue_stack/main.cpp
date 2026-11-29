
#include <iostream>
using namespace std;

class CircularQueue
{
private:
    static const int capacity = 5;

    int arr[capacity];
    int frontIndex = -1;
    int rearIndex = -1;

public:

    void enqueue(int value)
    {
        if (full())
        {
            cout << "Queue is full!\n";
            return;
        }

        if (empty())
        {
            frontIndex = 0;
            rearIndex = 0;
        }
        else
        {
            rearIndex = (rearIndex + 1) % capacity;
        }

        arr[rearIndex] = value;
    }

    bool dequeue(int &data)
    {
        if (empty())
            return false;

        data = arr[frontIndex];

        if (frontIndex == rearIndex)
        {
            frontIndex = -1;
            rearIndex = -1;
        }
        else
        {
            frontIndex = (frontIndex + 1) % capacity;
        }

        return true;
    }

    int front()
    {
        if (empty())
            return -1;

        return arr[frontIndex];
    }

    int back()
    {
        if (empty())
            return -1;

        return arr[rearIndex];
    }

    bool empty()
    {
        return frontIndex == -1;
    }

    bool full()
    {
        return !empty() &&
               (rearIndex + 1) % capacity == frontIndex;
    }

    int size()
    {
        if (empty())
            return 0;

        if (rearIndex >= frontIndex)
            return rearIndex - frontIndex + 1;

        return capacity - frontIndex + rearIndex + 1;
    }
};

// Stack using two Circular Queues
class Stack
{
private:
    CircularQueue queue1;
    CircularQueue queue2;

public:

    // Push an element
    void push(int value)
    {
        // Insert the new element into queue2
        queue2.enqueue(value);

        int data;

        // Move all elements from queue1 to queue2
        while (queue1.dequeue(data))
        {
            queue2.enqueue(data);
        }

        // Swap the queues
        CircularQueue temp = queue1;
        queue1 = queue2;
        queue2 = temp;
    }

    // Pop an element
    bool pop(int &data)
    {
        return queue1.dequeue(data);
    }

    // Check if the stack is empty
    bool empty()
    {
        return queue1.empty();
    }

    // Get the top element
    int top()
    {
        return queue1.front();
    }

    // Get the number of elements
    int size()
    {
        return queue1.size();
    }
};

int main()
{
    Stack s;

    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);

    int data;

    cout << "Stack size: " << s.size() << endl;
    cout << "Stack top: " << s.top() << endl;

    while (s.pop(data))
    {
        cout << data << endl;
    }

    return 0;
}
