
#include <iostream>
#include <string>
using namespace std;

class MyVector
{
private:
    int* arr;
    int size;
    int capacity;

    void expand()
    {
        int newCapacity;

        if (capacity == 0)
            newCapacity = 2;
        else
            newCapacity = capacity * 2;

        int* newArr = new int[newCapacity];

        for (int i = 0; i < size; i++)
        {
            newArr[i] = arr[i];
        }

        delete[] arr;

        arr = newArr;
        capacity = newCapacity;
    }

public:
    // Constructor
    MyVector()
    {
        arr = nullptr;
        size = 0;
        capacity = 0;
    }

    // Destructor
    ~MyVector()
    {
        delete[] arr;
    }

    // Return current size
    int getSize()
    {
        return size;
    }

    // Return current capacity
    int getCapacity()
    {
        return capacity;
    }

    // Access elements using indexing
    int& operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Invalid index!" << endl;
            return arr[0];
        }

        return arr[index];
    }

    // Add an element
    void push_back(int value)
    {
        if (size == capacity)
        {
            expand();
        }

        arr[size] = value;
        size++;
    }

    // Remove last element
    void pop_back()
    {
        if (size > 0)
        {
            size--;
        }
    }

    // Remove all elements but keep capacity
    void clear()
    {
        size = 0;
    }

    // Display elements
    void display()
    {
        for (int i = 0; i < size; i++)
        {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};

int main()
{
    MyVector v;

    v.push_back(10);
    v.push_back(20);

    cout << "Size: " << v.getSize() << endl;
    cout << "Capacity: " << v.getCapacity() << endl;

    v.push_back(30);

    cout << "After expansion:" << endl;
    cout << "Size: " << v.getSize() << endl;
    cout << "Capacity: " << v.getCapacity() << endl;

    v.push_back(40);
    v.push_back(50);

    v.display();

    // Modify an element
    v[0] = 100;

    cout << "After modifying index 0:" << endl;
    v.display();

    // Remove last element
    v.pop_back();

    cout << "After pop_back:" << endl;
    v.display();

    // Clear elements
    v.clear();

    cout << "After clear:" << endl;
    cout << "Size: " << v.getSize() << endl;
    cout << "Capacity: " << v.getCapacity() << endl;

    return 0;
}
