
#include <iostream>
#include <string>
using namespace std;

template <typename T>
class MyVector
{
private:
    T* arr;
    int size;
    int capacity;

    // Double the capacity
    void expand()
    {
        int newCapacity;

        if (capacity == 0)
            newCapacity = 2;
        else
            newCapacity = capacity * 2;

        T* newArr = new T[newCapacity];

        // Copy old elements
        for (int i = 0; i < size; i++)
        {
            newArr[i] = arr[i];
        }

        // Delete old array
        delete[] arr;

        // Point to new array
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

    // Get size
    int getSize() const
    {
        return size;
    }

    // Get capacity
    int getCapacity() const
    {
        return capacity;
    }

    // Access elements using []
    T& operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Invalid index!" << endl;
            return arr[0];
        }

        return arr[index];
    }

    // Add element
    void push_back(const T& value)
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
    void display() const
    {
        for (int i = 0; i < size; i++)
        {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};


// Customer class for testing
class Customer
{
public:
    string name;
    int age;

    Customer()
    {
        name = "";
        age = 0;
    }

    Customer(string n, int a)
    {
        name = n;
        age = a;
    }
};


// Main function
int main()
{
    // Test with int
    cout << "INTEGER VECTOR" << endl;

    MyVector<int> numbers;

    numbers.push_back(10);
    numbers.push_back(20);
    numbers.push_back(30);
    numbers.push_back(40);
    numbers.push_back(50);

    numbers.display();

    cout << "Size: " << numbers.getSize() << endl;
    cout << "Capacity: " << numbers.getCapacity() << endl;

    numbers[0] = 100;

    cout << "After modifying first element: ";
    numbers.display();

    numbers.pop_back();

    cout << "After pop_back: ";
    numbers.display();


    // Test with double
    cout << "\nDOUBLE VECTOR" << endl;

    MyVector<double> prices;

    prices.push_back(10.5);
    prices.push_back(20.75);
    prices.push_back(30.25);

    prices.display();


    // Test with Customer
    cout << "\nCUSTOMER VECTOR" << endl;

    MyVector<Customer> customers;

    customers.push_back(Customer("Ahmed", 20));
    customers.push_back(Customer("Omar", 22));
    customers.push_back(Customer("Ali", 25));

    for (int i = 0; i < customers.getSize(); i++)
    {
        cout << customers[i].name << " "
             << customers[i].age << endl;
    }


    // Test clear
    cout << "\nCLEAR TEST" << endl;

    numbers.clear();

    cout << "Size after clear: "
         << numbers.getSize() << endl;

    cout << "Capacity after clear: "
         << numbers.getCapacity() << endl;

    return 0;
}
