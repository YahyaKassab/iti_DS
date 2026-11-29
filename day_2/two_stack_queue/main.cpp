
#include <iostream>
#include <stack>
using namespace std;

class Queue {
private:
    stack<int> stack1;
    stack<int> stack2;

public:
    // Insert an element
    void enqueue(int data) {
        stack1.push(data);
    }

    // Remove an element
    bool dequeue(int &data) {
        if (stack1.empty() && stack2.empty())
            return false;

        // Move elements only if stack2 is empty
        if (stack2.empty()) {
            while (!stack1.empty()) {
                stack2.push(stack1.top());
                stack1.pop();
            }
        }

        data = stack2.top();
        stack2.pop();

        return true;
    }

    // Check if the queue is empty
    bool empty() {
        return stack1.empty() && stack2.empty();
    }

    // Get the front element
    bool front(int &data) {
        if (stack1.empty() && stack2.empty())
            return false;

        if (stack2.empty()) {
            while (!stack1.empty()) {
                stack2.push(stack1.top());
                stack1.pop();
            }
        }

        data = stack2.top();
        return true;
    }
};

int main() {
    Queue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    int data;

    while (q.dequeue(data)) {
        cout << data << " ";
    }

    return 0;
}
