#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// a. Struct representing a Patient in the Hospital Registration System
struct Patient {
    int id;
    string name;
    int age;
    string conditionDescription;
    int priority; // b. Priority factor based on patient's condition (1 = Critical, 2 = Serious, 3 = Moderate, 4 = Mild)
    int arrivalOrder; // Tie-breaker for FCFS within the same priority level
};

// c. Custom Priority Queue implementation (Min-Heap based on priority, then arrivalOrder)
class PriorityQueue {
private:
    Patient* heap;
    int capacity;
    int size;

    // Helper function to compare two patients
    // Returns true if p1 has higher priority (smaller priority number) than p2
    bool hasHigherPriority(const Patient& p1, const Patient& p2) {
        if (p1.priority != p2.priority) {
            return p1.priority < p2.priority;
        }
        return p1.arrivalOrder < p2.arrivalOrder;
    }

    void swapPatients(Patient& a, Patient& b) {
        Patient temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (hasHigherPriority(heap[index], heap[parent])) {
                swapPatients(heap[index], heap[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        int highest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && hasHigherPriority(heap[left], heap[highest])) {
            highest = left;
        }
        if (right < size && hasHigherPriority(heap[right], heap[highest])) {
            highest = right;
        }

        if (highest != index) {
            swapPatients(heap[index], heap[highest]);
            heapifyDown(highest);
        }
    }

public:
    PriorityQueue(int cap = 100) {
        capacity = cap;
        heap = new Patient[capacity];
        size = 0;
    }

    ~PriorityQueue() {
        delete[] heap;
    }

    bool isEmpty() const {
        return size == 0;
    }

    bool isFull() const {
        return size == capacity;
    }

    int getSize() const {
        return size;
    }

    // Enqueue a patient into the priority queue
    void enqueue(Patient p) {
        if (isFull()) {
            cout << "\n[Error] Hospital waiting queue is full! Cannot register more patients.\n";
            return;
        }
        heap[size] = p;
        heapifyUp(size);
        size++;
    }

    // Dequeue (treat) the highest priority patient
    Patient dequeue() {
        Patient topPatient = heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (size > 0) {
            heapifyDown(0);
        }
        return topPatient;
    }

    // Peek at the next patient to be treated without removing them
    Patient peek() const {
        return heap[0];
    }

    // Display all waiting patients sorted by priority
    void displayQueue() const {
        if (isEmpty()) {
            cout << "\nNo patients currently waiting in the queue.\n";
            return;
        }

        // Create a temporary copy to display in exact priority order without altering original heap
        PriorityQueue tempQueue(capacity);
        for (int i = 0; i < size; i++) {
            tempQueue.enqueue(heap[i]);
        }

        cout << "\n=====================================================================================\n";
        cout << left << setw(8) << "ID"
             << setw(20) << "Patient Name"
             << setw(6) << "Age"
             << setw(16) << "Severity Level"
             << "Condition / Symptoms\n";
        cout << "-------------------------------------------------------------------------------------\n";

        while (!tempQueue.isEmpty()) {
            Patient p = tempQueue.dequeue();
            string severityLabel;
            switch (p.priority) {
                case 1: severityLabel = "1 (Critical)"; break;
                case 2: severityLabel = "2 (Serious)"; break;
                case 3: severityLabel = "3 (Moderate)"; break;
                case 4: severityLabel = "4 (Mild)"; break;
                default: severityLabel = "Unknown"; break;
            }

            cout << left << setw(8) << p.id
                 << setw(20) << p.name
                 << setw(6) << p.age
                 << setw(16) << severityLabel
                 << p.conditionDescription << "\n";
        }
        cout << "=====================================================================================\n";
    }
};

string getSeverityText(int priority) {
    switch (priority) {
        case 1: return "Critical (Immediate Attention)";
        case 2: return "Serious (Urgent)";
        case 3: return "Moderate (Standard)";
        case 4: return "Mild (Non-Urgent)";
        default: return "Unknown";
    }
}

int main() {
    PriorityQueue hospitalQueue(100);
    int choice;
    int nextPatientId = 101;
    int arrivalCounter = 1;

    // Pre-populating a few sample records for immediate testing/demonstration
    hospitalQueue.enqueue({nextPatientId++, "Ali Raza", 45, "Mild fever and cough", 4, arrivalCounter++});
    hospitalQueue.enqueue({nextPatientId++, "Sara Khan", 29, "Severe chest pain", 1, arrivalCounter++});
    hospitalQueue.enqueue({nextPatientId++, "Usman Tariq", 34, "Fractured wrist", 2, arrivalCounter++});

    while (true) {
        cout << "\n--- HOSPITAL PATIENT REGISTRATION SYSTEM (PRIORITY QUEUE) ---\n";
        cout << "1. Register New Patient\n";
        cout << "2. Treat Next Patient (Dequeue Highest Priority)\n";
        cout << "3. View Next Patient to be Treated (Peek)\n";
        cout << "4. Display All Waiting Patients (Priority Order)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number between 1 and 5.\n";
            continue;
        }

        if (choice == 1) {
            Patient p;
            p.id = nextPatientId++;
            p.arrivalOrder = arrivalCounter++;

            cin.ignore(); // Clear newline from buffer
            cout << "Enter Patient Name: ";
            getline(cin, p.name);

            cout << "Enter Patient Age: ";
            while (!(cin >> p.age) || p.age <= 0) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Please enter a valid positive age: ";
            }

            cin.ignore();
            cout << "Enter Condition / Symptoms: ";
            getline(cin, p.conditionDescription);

            cout << "\nSelect Condition Priority Level:\n";
            cout << "  1 - Critical (Life-threatening / Heart Attack / Trauma)\n";
            cout << "  2 - Serious (Fracture / High Fever / Severe Pain)\n";
            cout << "  3 - Moderate (Infection / Sprain / Moderate Pain)\n";
            cout << "  4 - Mild (Routine Checkup / Minor Cold)\n";
            cout << "Enter Priority (1-4): ";
            while (!(cin >> p.priority) || p.priority < 1 || p.priority > 4) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid priority. Enter a number between 1 and 4: ";
            }

            hospitalQueue.enqueue(p);
            cout << "\n[Success] Patient '" << p.name << "' registered with ID " << p.id
                 << " | Priority: " << getSeverityText(p.priority) << "\n";

        } else if (choice == 2) {
            if (hospitalQueue.isEmpty()) {
                cout << "\nNo patients in the queue to treat.\n";
            } else {
                Patient nextP = hospitalQueue.dequeue();
                cout << "\n>>> CALLING NEXT PATIENT FOR TREATMENT <<<\n";
                cout << "ID        : " << nextP.id << "\n";
                cout << "Name      : " << nextP.name << "\n";
                cout << "Age       : " << nextP.age << "\n";
                cout << "Priority  : " << getSeverityText(nextP.priority) << "\n";
                cout << "Condition : " << nextP.conditionDescription << "\n";
            }

        } else if (choice == 3) {
            if (hospitalQueue.isEmpty()) {
                cout << "\nNo patients currently waiting.\n";
            } else {
                Patient nextP = hospitalQueue.peek();
                cout << "\n--- NEXT PATIENT IN LINE ---\n";
                cout << "ID: " << nextP.id << " | Name: " << nextP.name
                     << " | Priority: " << getSeverityText(nextP.priority)
                     << " | Condition: " << nextP.conditionDescription << "\n";
            }

        } else if (choice == 4) {
            hospitalQueue.displayQueue();

        } else if (choice == 5) {
            cout << "Exiting Hospital Registration System. Goodbye!\n";
            break;

        } else {
            cout << "Invalid choice. Please select between 1 and 5.\n";
        }
    }

    return 0;
}
