#include <iostream>
using namespace std;


void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int prev = i - 1;

        while (prev >= 0 && arr[prev] > key) {
            arr[prev + 1] = arr[prev];
            prev--;
        }

        arr[prev + 1] = key;
    }
}

int main() {
    int arr[] = {8, 4, 6, 2, 1};
    int n = 5;

    insertionSort(arr, n);

    cout << "Sorted array: ";

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
