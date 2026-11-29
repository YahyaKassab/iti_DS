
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
        {
            return false;
        }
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


int main()
{
    CircularQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.enqueue(50);

    int data;
    q.dequeue(data)? cout << data<<endl : cout <<"queue is empty"<<endl;
    q.enqueue(60);
    q.enqueue(70);
    q.enqueue(80);
    q.enqueue(90);
    q.dequeue(data)? cout << data<<endl : cout <<"queue is empty"<<endl;
    q.dequeue(data)? cout << data<<endl : cout <<"queue is empty"<<endl;
    q.dequeue(data)? cout << data<<endl : cout <<"queue is empty"<<endl;
    q.dequeue(data)? cout << data<<endl : cout <<"queue is empty"<<endl;
    q.dequeue(data)? cout << data<<endl : cout <<"queue is empty"<<endl;
    q.dequeue(data)? cout << data<<endl : cout <<"queue is empty"<<endl;

    // Remove everything
    while (!q.empty())
        q.dequeue(data);


    return 0;
}
