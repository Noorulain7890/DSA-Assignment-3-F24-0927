#include <iostream>
#include <string>
using namespace std;

const int N = 10;

struct Record {
    string id;
    string name;
    string medicine;
    int priority;
};

// Original pharmacy records
Record records[N] = {
    {"2701", "Noorulain", "Paracetamol", 3},
    {"2702", "Ayesha Khan", "Cough Syrup", 3},
    {"2703", "Ali Ahmed", "Vitamin Tablets", 3},
    {"2704", "Fatima Noor", "Antibiotic Tablets", 3},
    {"2705", "Usman Ali", "Pain Relief Gel", 3},
    {"2706", "Maryam Shah", "Eye Drops", 3},
    {"2707", "Hassan Raza", "Allergy Tablets", 3},
    {"2708", "Sana Malik", "Cough Medicine", 3},
    {"2709", "Bilal Ahmed", "Calcium Tablets", 3},
    {"2710", "Iqra Noor", "First Aid Cream", 3}
};

Record vip = {"2799", "VIP Customer", "Urgent Medicine", 1};

void printRecord(Record r) {
    cout << "[" << r.id << " | " << r.name
         << " | " << r.medicine
         << " | P" << r.priority << "]";
}

// ==================================================
// TASK 1: QUEUE USING SINGLY LINKED LIST
// ==================================================

struct QNode {
    Record data;
    QNode* next;
};

class Queue {
private:
    QNode* frontNode;
    QNode* rearNode;
    int count;

public:
    Queue() {
        frontNode = NULL;
        rearNode = NULL;
        count = 0;
    }

    bool isEmpty() {
        return frontNode == NULL;
    }

    void enqueue(Record r) {
        QNode* newNode = new QNode;
        newNode->data = r;
        newNode->next = NULL;

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty! Dequeue not possible.\n";
            return;
        }

        QNode* temp = frontNode;
        cout << "Removed: ";
        printRecord(temp->data);
        cout << endl;

        frontNode = frontNode->next;
        delete temp;
        count--;

        if (frontNode == NULL)
            rearNode = NULL;
    }

    void front() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
        } else {
            cout << "Front: ";
            printRecord(frontNode->data);
            cout << endl;
        }
    }

    void status() {
        if (isEmpty()) {
            cout << "Front: NULL | Rear: NULL | Size: 0\n";
        } else {
            cout << "Front: ";
            printRecord(frontNode->data);

            cout << "\nRear: ";
            printRecord(rearNode->data);

            cout << "\nCurrent Size: " << count << endl;
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        QNode* temp = frontNode;

        cout << "FRONT -> ";
        while (temp != NULL) {
            printRecord(temp->data);
            cout << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    void clearQueue() {
        while (!isEmpty())
            dequeue();
    }
};

void task1() {
    cout << "\n========== TASK 1: QUEUE ==========\n";

    Queue q;

    cout << "\nInserting all 10 records:\n";

    for (int i = 0; i < N; i++) {
        q.enqueue(records[i]);
        printRecord(records[i]);
        cout << " inserted.\n";
    }

    cout << "\nComplete Queue:\n";
    q.display();

    cout << "\nRemoving first three customers:\n";

    for (int i = 0; i < 3; i++) {
        q.dequeue();
        q.status();
        cout << "----------------------\n";
    }

    cout << "\nQueue after three removals:\n";
    q.display();

    cout << "\nRemoving remaining customers:\n";
    q.clearQueue();

    cout << "\nFinal Queue:\n";
    q.display();

    cout << "\nTesting dequeue on empty queue:\n";
    q.dequeue();
}

// ==================================================
// TASK 2: PRIORITY QUEUE USING SORTED LINKED LIST
// ==================================================

struct PNode {
    Record data;
    PNode* next;
};

class PriorityQueue {
private:
    PNode* head;

public:
    PriorityQueue() {
        head = NULL;
    }

    bool isEmpty() {
        return head == NULL;
    }

    void insert(Record r) {
        PNode* newNode = new PNode;
        newNode->data = r;
        newNode->next = NULL;

        if (head == NULL || r.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            PNode* temp = head;

            // Equal priorities stay in arrival order
            while (temp->next != NULL &&
                   temp->next->data.priority <= r.priority) {
                temp = temp->next;
            }

            newNode->next = temp->next;
            temp->next = newNode;
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Priority Queue is empty.\n";
            return;
        }

        PNode* temp = head;

        cout << "HEAD -> ";
        while (temp != NULL) {
            printRecord(temp->data);
            cout << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    void serveAll() {
        cout << "\nServing order:\n";

        while (head != NULL) {
            PNode* temp = head;

            cout << "Served: ";
            printRecord(temp->data);
            cout << endl;

            head = head->next;
            delete temp;
        }

        cout << "Priority Queue is now empty.\n";
    }
};

void task2() {
    cout << "\n========== TASK 2: PRIORITY QUEUE ==========\n";

    PriorityQueue pq;

    for (int i = 0; i < N; i++) {
        cout << "\nInserting: ";
        printRecord(records[i]);
        cout << endl;

        pq.insert(records[i]);

        cout << "Priority Queue after insertion:\n";
        pq.display();
    }

    pq.serveAll();
}

// ==================================================
// TASK 3: DEQUE USING DOUBLY LINKED LIST
// ==================================================

struct DNode {
    Record data;
    DNode* prev;
    DNode* next;
};

class Deque {
private:
    DNode* frontNode;
    DNode* rearNode;

public:
    Deque() {
        frontNode = NULL;
        rearNode = NULL;
    }

    bool isEmpty() {
        return frontNode == NULL;
    }

    void insertFront(Record r) {
        DNode* newNode = new DNode;
        newNode->data = r;
        newNode->prev = NULL;
        newNode->next = frontNode;

        if (isEmpty()) {
            rearNode = newNode;
        } else {
            frontNode->prev = newNode;
        }

        frontNode = newNode;
    }

    void insertRear(Record r) {
        DNode* newNode = new DNode;
        newNode->data = r;
        newNode->next = NULL;
        newNode->prev = rearNode;

        if (isEmpty()) {
            frontNode = newNode;
        } else {
            rearNode->next = newNode;
        }

        rearNode = newNode;
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete front.\n";
            return;
        }

        DNode* temp = frontNode;

        cout << "Deleted from front: ";
        printRecord(temp->data);
        cout << endl;

        frontNode = frontNode->next;

        if (frontNode == NULL) {
            rearNode = NULL;
        } else {
            frontNode->prev = NULL;
        }

        delete temp;
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete rear.\n";
            return;
        }

        DNode* temp = rearNode;

        cout << "Deleted from rear: ";
        printRecord(temp->data);
        cout << endl;

        rearNode = rearNode->prev;

        if (rearNode == NULL) {
            frontNode = NULL;
        } else {
            rearNode->next = NULL;
        }

        delete temp;
    }

    void display() {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        DNode* temp = frontNode;

        cout << "FRONT <-> ";
        while (temp != NULL) {
            printRecord(temp->data);
            cout << " <-> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

void task3() {
    cout << "\n========== TASK 3: DEQUE ==========\n";

    Deque dq;

    cout << "\nInserting original records at rear:\n";

    for (int i = 0; i < N; i++) {
        dq.insertRear(records[i]);
        cout << "Inserted at rear: ";
        printRecord(records[i]);
        cout << endl;
        dq.display();
    }

    cout << "\nInserting VIP record at front:\n";
    dq.insertFront(vip);
    dq.display();

    cout << "\nRemoving most recently arrived original record:\n";
    dq.deleteRear();
    dq.display();

    cout << "\nDemonstrating deletion from front:\n";
    dq.deleteFront();
    dq.display();

    cout << "\nDemonstrating insertion at front:\n";
    dq.insertFront(vip);
    dq.display();

    cout << "\nDemonstrating insertion at rear:\n";
    dq.insertRear(records[9]);
    dq.display();

    cout << "\nDemonstrating deletion from rear:\n";
    dq.deleteRear();
    dq.display();
}

// ==================================================
// TASK 4: LINEAR SEARCH AND BINARY SEARCH
// ==================================================

void linearSearch(Record arr[], string target) {
    int comparisons = 0;
    bool found = false;

    cout << "\nLinear Search for ID: " << target << endl;

    for (int i = 0; i < N; i++) {
        comparisons++;

        if (arr[i].id == target) {
            cout << "Result: FOUND\n";
            cout << "Record: ";
            printRecord(arr[i]);
            cout << "\nPosition: " << i << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Result: NOT FOUND\n";

    cout << "Comparisons: " << comparisons << endl;
}

// Manual insertion sort
void insertionSort(Record arr[]) {
    for (int i = 1; i < N; i++) {
        Record key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j].id > key.id) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

void binarySearch(Record arr[], string target) {
    int low = 0;
    int high = N - 1;
    int comparisons = 0;
    bool found = false;

    cout << "\nBinary Search for ID: " << target << endl;

    while (low <= high) {
        int mid = (low + high) / 2;

        cout << "Low = " << low
             << ", Mid = " << mid
             << ", High = " << high << endl;

        comparisons++;

        if (arr[mid].id == target) {
            cout << "Result: FOUND\n";
            cout << "Record: ";
            printRecord(arr[mid]);
            cout << "\nPosition: " << mid << endl;
            found = true;
            break;
        } else if (target < arr[mid].id) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    if (!found)
        cout << "Result: NOT FOUND\n";

    cout << "Comparisons: " << comparisons << endl;
}

void task4() {
    cout << "\n========== TASK 4: SEARCHING ==========\n";

    Record arr[N];

    // Copy original records
    for (int i = 0; i < N; i++) {
        arr[i] = records[i];
    }

    cout << "\nOriginal Unsorted Array:\n";
    for (int i = 0; i < N; i++) {
        cout << arr[i].id << " ";
    }
    cout << endl;

    cout << "\n--- A. LINEAR SEARCH ---\n";

    linearSearch(arr, "2708");
    linearSearch(arr, "2700");

    cout << "\n--- B. MANUAL INSERTION SORT ---\n";

    insertionSort(arr);

    cout << "Sorted Array:\n";
    for (int i = 0; i < N; i++) {
        cout << arr[i].id << " ";
    }
    cout << endl;

    cout << "\n--- BINARY SEARCH ---\n";

    binarySearch(arr, "2708");
    binarySearch(arr, "2700");
}

// ==================================================
// MAIN MENU
// ==================================================

int main() {
    int choice;

    cout << "========================================\n";
    cout << "       UNIVERSITY OF HARIPUR\n";
    cout << "          ASSIGNMENT 3\n";
    cout << "    PHARMACY SERVICE COUNTER SYSTEM\n";
    cout << "========================================\n";
    cout << "Student Name: Noorulain\n";
    cout << "Roll Number: F24-0927\n";
    cout << "RR = 27 | T = 2 | U = 7\n";
    cout << "Total Records = 10\n";

    do {
        cout << "\n\n============== MAIN MENU ==============\n";
        cout << "1. Queue using Singly Linked List\n";
        cout << "2. Priority Queue using Sorted Linked List\n";
        cout << "3. Deque using Doubly Linked List\n";
        cout << "4. Linear Search and Binary Search\n";
        cout << "5. Run All Tasks\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                task1();
                break;

            case 2:
                task2();
                break;

            case 3:
                task3();
                break;

            case 4:
                task4();
                break;

            case 5:
                task1();
                task2();
                task3();
                task4();
                break;

            case 0:
                cout << "Program closed successfully.\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
