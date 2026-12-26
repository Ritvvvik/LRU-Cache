#include <iostream>
#include "LRUCache.h"
using namespace std;

int main() {
    int capacity;
    cout << "Enter cache capacity: ";
    cin >> capacity;
    if (capacity <= 0) return 0;

    LRUCache cache(capacity);
    int choice;

    while (true) {
        cout << "\n===== LRU CACHE =====\n"
             << "1. Put\n2. Get\n3. Display\n4. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            int key, value;
            cout << "Key: "; cin >> key;
            cout << "Value: "; cin >> value;
            cache.put(key, value);
        } else if (choice == 2) {
            int key;
            cout << "Key: "; cin >> key;
            int value = cache.get(key);
            cout << (value == -1 ? "Key not found.\n" : "Value: " + to_string(value) + "\n");
        } else if (choice == 3) {
            cache.display();
        } else if (choice == 4) {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}