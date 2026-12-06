
#include <iostream>
using namespace std;

class Node {
public:
    string key;
    string value;
    Node* next;

    Node(string k, string v) {
        key = k;
        value = v;
        next = NULL;
    }
};

class HashTable {
private:
    int size;
    Node** table;

    int hashFunction(string key) {
        unsigned long int hash = 0;

        for (int i = 0; i < key.length(); i++) {
            hash = hash * 31 + key[i];
        }

        return hash % size;
    }

public:
    HashTable(int s) {
        size = s;
        table = new Node*[size];

        for (int i = 0; i < size; i++)
            table[i] = NULL;
    }

    void insert(string key, string value) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                current->value = value;
                return;
            }

            current = current->next;
        }

        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    string search(string key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key)
                return current->value;

            current = current->next;
        }

        return "Key Not Found";
    }

    void remove(string key) {
        int index = hashFunction(key);

        Node* current = table[index];
        Node* previous = NULL;

        while (current != NULL) {
            if (current->key == key) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                cout << "Key Deleted Successfully" << endl;
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Key Not Found" << endl;
    }

    void display() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];

            cout << "Index " << i << " : ";

            while (current != NULL) {
                cout << current->key << ":" << current->value << " ";
                current = current->next;
            }

            cout << endl;
        }
    }
};

int main() {
    HashTable dict(10);

    dict.insert("name", "Ahmed");
    dict.insert("age", "23");
    dict.insert("city", "Cairo");

    cout << "Name: " << dict.search("name") << endl;
    cout << "Age: " << dict.search("age") << endl;

    cout << "\nHash Table:" << endl;
    dict.display();

    dict.insert("age", "25");

    cout << "\nAfter Updating Age:" << endl;
    dict.display();

    dict.remove("city");

    cout << "\nAfter Removing City:" << endl;
    dict.display();

    return 0;
}
