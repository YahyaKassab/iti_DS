
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = NULL;
    }
};

class LinkedList {
public:
    Node* head;

    LinkedList() {
        head = NULL;
    }
void insert(int value) {
    Node* newNode = new Node(value);

    if (head == NULL) {
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}
    LinkedList& bubbleSort() {
        if (head == NULL)
            return *this;

        bool swapped;

        do {
            swapped = false;
            Node* temp = head;

            while (temp->next != NULL) {
                if (temp->data > temp->next->data) {
                    int x = temp->data;
                    temp->data = temp->next->data;
                    temp->next->data = x;

                    swapped = true;
                }

                temp = temp->next;
            }

        } while (swapped);
        return *this;
    }


LinkedList& selectionSort() {
    Node* temp = head;

    while (temp != NULL) {
        Node* min = temp;
        Node* current = temp->next;

        while (current != NULL) {
            if (current->data < min->data) {
                min = current;
            }

            current = current->next;
        }

        // Swap values
        int x = temp->data;
        temp->data = min->data;
        min->data = x;

        temp = temp->next;
    }
    return *this;
}


int binarySearch(int value) {
    int left = 0;
    int right = 0;

    Node* temp = head;

    // Count the number of nodes
    while (temp != NULL) {
        right++;
        temp = temp->next;
    }

    right--;

    while (left <= right) {
        int mid = (left + right) / 2;

        // Go to the middle node
        Node* current = head;

        for (int i = 0; i < mid; i++) {
            current = current->next;
        }

        if (current->data == value) {
            return mid;
        }
        else if (current->data < value) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return -1;
}


    void display() {
        Node* temp = head;

        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL" << endl;
    }
};
int main() {
    LinkedList list;

    list.insert(5);
    list.insert(2);
    list.insert(8);
    list.insert(1);
    list.insert(4);

    cout << "Before sorting: ";
    list.display();

    int find5 = list.bubbleSort().binarySearch(5);

    cout << "After sorting: ";
    list.display();

    if (find5 != -1)
        cout << "5 is at index: " << find5;
    else
        cout << "5 not found";

    return 0;
}
