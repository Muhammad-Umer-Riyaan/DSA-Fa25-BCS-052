#include <iostream>
#include <cmath>

using namespace std;

// ============================================================================
// LAB TASK 1: Summation of X^2 from user-entered start to stop value
// ============================================================================
void runLabTask1() {
    int startVal, stopVal;
    long long sum = 0;

    cout << "\n--- LAB TASK 1: SUMMATION OF X^2 ---\n";
    cout << "Enter starting value of X: ";
    cin >> startVal;
    cout << "Enter stopping value of X: ";
    cin >> stopVal;

    if (startVal > stopVal) {
        cout << "[Error] Starting value cannot be greater than stopping value.\n";
        return;
    }

    cout << "Series: ";
    for (int x = startVal; x <= stopVal; x++) {
        long long term = 1LL * x * x;
        sum += term;
        cout << x << "^2";
        if (x < stopVal) cout << " + ";
    }
    cout << "\nTotal Summation (sum of X^2 from " << startVal << " to " << stopVal << ") = " << sum << "\n";
}

// ============================================================================
// LAB TASK 2 & LAB TASK 3: Array List Class with Linear Search (using while loop)
// ============================================================================
class ArrayList {
private:
    int* arr;
    int capacity;
    int size;

public:
    ArrayList(int cap = 100) {
        capacity = cap;
        arr = new int[capacity];
        size = 0;
    }

    ~ArrayList() {
        delete[] arr;
    }

    bool isFull() const {
        return size == capacity;
    }

    bool isEmpty() const {
        return size == 0;
    }

    // Lab Task 3: Linear Search using a while loop
    int linearSearch(int target) const {
        int i = 0;
        while (i < size) {
            if (arr[i] == target) {
                return i; // Return index if found
            }
            i++;
        }
        return -1; // Not found
    }

    // 1. Insert the value at end of the list
    void insertAtEnd(int value) {
        if (isFull()) {
            cout << "[Error] Array List is full! Cannot insert.\n";
            return;
        }
        arr[size] = value;
        size++;
        cout << "[Success] Inserted " << value << " at the end of the list.\n";
    }

    // 2. Insert the value at start of the list
    void insertAtStart(int value) {
        if (isFull()) {
            cout << "[Error] Array List is full! Cannot insert.\n";
            return;
        }
        for (int i = size; i > 0; i--) {
            arr[i] = arr[i - 1];
        }
        arr[0] = value;
        size++;
        cout << "[Success] Inserted " << value << " at the start of the list.\n";
    }

    // 3. Insert the value after specific value
    void insertAfterValue(int targetValue, int newValue) {
        if (isFull()) {
            cout << "[Error] Array List is full! Cannot insert.\n";
            return;
        }
        int index = linearSearch(targetValue);
        if (index == -1) {
            cout << "[Error] Value " << targetValue << " not found in the list.\n";
            return;
        }
        for (int i = size; i > index + 1; i--) {
            arr[i] = arr[i - 1];
        }
        arr[index + 1] = newValue;
        size++;
        cout << "[Success] Inserted " << newValue << " after " << targetValue << ".\n";
    }

    // 4. Insert the value before specific value
    void insertBeforeValue(int targetValue, int newValue) {
        if (isFull()) {
            cout << "[Error] Array List is full! Cannot insert.\n";
            return;
        }
        int index = linearSearch(targetValue);
        if (index == -1) {
            cout << "[Error] Value " << targetValue << " not found in the list.\n";
            return;
        }
        for (int i = size; i > index; i--) {
            arr[i] = arr[i - 1];
        }
        arr[index] = newValue;
        size++;
        cout << "[Success] Inserted " << newValue << " before " << targetValue << ".\n";
    }

    // 5. Display the array list
    void display() const {
        if (isEmpty()) {
            cout << "Array List is currently empty.\n";
            return;
        }
        cout << "Array List Elements (" << size << "): [ ";
        for (int i = 0; i < size; i++) {
            cout << arr[i];
            if (i < size - 1) cout << ", ";
        }
        cout << " ]\n";
    }

    // 6. Delete the value from end of the list
    void deleteFromEnd() {
        if (isEmpty()) {
            cout << "[Error] Array List is empty! Nothing to delete.\n";
            return;
        }
        int removed = arr[size - 1];
        size--;
        cout << "[Success] Deleted " << removed << " from the end of the list.\n";
    }

    // 7. Delete the value from start of the list
    void deleteFromStart() {
        if (isEmpty()) {
            cout << "[Error] Array List is empty! Nothing to delete.\n";
            return;
        }
        int removed = arr[0];
        for (int i = 0; i < size - 1; i++) {
            arr[i] = arr[i + 1];
        }
        size--;
        cout << "[Success] Deleted " << removed << " from the start of the list.\n";
    }

    // 8. Delete specific value
    void deleteSpecificValue(int targetValue) {
        if (isEmpty()) {
            cout << "[Error] Array List is empty! Nothing to delete.\n";
            return;
        }
        int index = linearSearch(targetValue);
        if (index == -1) {
            cout << "[Error] Value " << targetValue << " not found in the list.\n";
            return;
        }
        for (int i = index; i < size - 1; i++) {
            arr[i] = arr[i + 1];
        }
        size--;
        cout << "[Success] Deleted specific value " << targetValue << " from index " << index << ".\n";
    }
};

void runLabTask2And3() {
    ArrayList list(100);
    int choice, val, target;

    while (true) {
        cout << "\n--- LAB TASK 2 & 3: ARRAY LIST & LINEAR SEARCH ---\n";
        cout << "1. Insert value at end of the list\n";
        cout << "2. Insert value at start of the list\n";
        cout << "3. Insert value after specific value\n";
        cout << "4. Insert value before specific value\n";
        cout << "5. Display the array list\n";
        cout << "6. Delete value from end of the list\n";
        cout << "7. Delete value from start of the list\n";
        cout << "8. Delete specific value\n";
        cout << "9. Linear Search (Lab Task 3 - while loop)\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a valid number.\n";
            continue;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            cout << "Enter value to insert at end: ";
            cin >> val;
            list.insertAtEnd(val);
        } else if (choice == 2) {
            cout << "Enter value to insert at start: ";
            cin >> val;
            list.insertAtStart(val);
        } else if (choice == 3) {
            cout << "Enter existing value after which to insert: ";
            cin >> target;
            cout << "Enter new value to insert: ";
            cin >> val;
            list.insertAfterValue(target, val);
        } else if (choice == 4) {
            cout << "Enter existing value before which to insert: ";
            cin >> target;
            cout << "Enter new value to insert: ";
            cin >> val;
            list.insertBeforeValue(target, val);
        } else if (choice == 5) {
            list.display();
        } else if (choice == 6) {
            list.deleteFromEnd();
        } else if (choice == 7) {
            list.deleteFromStart();
        } else if (choice == 8) {
            cout << "Enter specific value to delete: ";
            cin >> target;
            list.deleteSpecificValue(target);
        } else if (choice == 9) {
            cout << "Enter value to search using Linear Search: ";
            cin >> target;
            int foundIndex = list.linearSearch(target);
            if (foundIndex != -1) {
                cout << "[Found] Value " << target << " found at index " << foundIndex
                     << " (Position " << foundIndex + 1 << ").\n";
            } else {
                cout << "[Not Found] Value " << target << " is not present in the Array List.\n";
            }
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }
}

int main() {
    int mainChoice;

    while (true) {
        cout << "\n================ DSA LAB 1 ================\n";
        cout << "1. Lab Task 1: Find Summation of X^2\n";
        cout << "2. Lab Task 2 & 3: Array List Operations & Linear Search\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> mainChoice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter 1, 2, or 3.\n";
            continue;
        }

        if (mainChoice == 1) {
            runLabTask1();
        } else if (mainChoice == 2) {
            runLabTask2And3();
        } else if (mainChoice == 3) {
            cout << "Exiting DSA Lab 1. Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }
    }

    return 0;
}
