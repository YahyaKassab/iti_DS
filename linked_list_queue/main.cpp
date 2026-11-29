
#include <iostream>
using namespace std;

class Node
    {
    public:
        int data;
        Node* next;

        Node(int d)
        {
            data = d;
            next = nullptr;
        }
    };
class LinkedQueue
{
private:
    Node* frontNode = nullptr;
    Node* rearNode = nullptr;

public:

    LinkedQueue() = default;

    LinkedQueue(const LinkedQueue& q)
    {
        Node* current = q.frontNode;

        while (current != nullptr)
        {
            enqueue(current->data);
            current = current->next;
        }
    }

    // Copy Assignment Operator
    LinkedQueue& operator=(const LinkedQueue& q)
    {
        if (this == &q)
            return *this;

        LinkedQueue temp(q);

        Node* tempNode = frontNode;
        frontNode = temp.frontNode;
        temp.frontNode = tempNode;

        tempNode = rearNode;
        rearNode = temp.rearNode;
        temp.rearNode = tempNode;

        return *this;
    }

    void enqueue(int value)
    {
        Node* newNode = new Node(value);

        if (empty())
        {
            frontNode = newNode;
            rearNode = newNode;
        }
        else
        {
            rearNode->next = newNode;
            rearNode = newNode;
        }
    }

    bool dequeue(int& data)
    {
        if (empty())
            return false;

        data = frontNode->data;

        Node* toDelete = frontNode;
        frontNode = frontNode->next;

        if (frontNode == nullptr)
            rearNode = nullptr;

        delete toDelete;

        return true;
    }

    int front()
    {
        if (empty())
            return -1;

        return frontNode->data;
    }

    int back()
    {
        if (empty())
            return -1;

        return rearNode->data;
    }

    bool empty()
    {
        return frontNode == nullptr;
    }

    // Size (without a count variable)
    int size()
    {
        int count = 0;
        Node* current = frontNode;

        while (current != nullptr)
        {
            count++;
            current = current->next;
        }

        return count;
    }

    void clear()
    {
        int data;

        while (dequeue(data));
    }

    ~LinkedQueue()
    {
        clear();
    }
};


int main()
{
    LinkedQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.enqueue(50);

    int data;

    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;

    q.enqueue(60);
    q.enqueue(70);

    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;
    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;
    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;
    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;
    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;
    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;
    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;

    q.enqueue(100);
    q.enqueue(200);
    q.clear();
    q.dequeue(data) ? cout << data << endl : cout << "Queue is empty" << endl;
    LinkedQueue q1;
    q1.enqueue(1);
    q1.enqueue(2);
    q1.enqueue(3);

    LinkedQueue q2(q1);
    LinkedQueue q3;
    q3 = q1;

    return 0;
}
