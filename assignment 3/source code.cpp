#include <iostream>
#include <string>
#include <ctime>
#include <cstring>
using namespace std;

// Student information and personalized values
const string STUDENT_NAME = "Muhammad Allah yar";
const string ROLL_NUMBER = "F24-0612";
const int RR = 12;
const int T = 1;
const int U = 2;
const int N = 8 + (RR % 5); // 10 records

struct Record {
    string id;
    string name;
    string detail;
    int priority;
};

void showBanner() {
    time_t now = time(0);
    tm *local = localtime(&now);
    char dateText[30], timeText[30];
    if (local != 0) {
        strftime(dateText, sizeof(dateText), "%d-%m-%Y", local);
        strftime(timeText, sizeof(timeText), "%I:%M:%S %p", local);
    } else {
        strcpy(dateText, "Unavailable");
        strcpy(timeText, "Unavailable");
    }

    cout << "========================================================\n";
    cout << "              DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                     ASSIGNMENT 3\n\n";
    cout << "Student Name : " << STUDENT_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NUMBER << "\n";
    cout << "Date         : " << dateText << "\n";
    cout << "Time         : " << timeText << "\n";
    cout << "========================================================\n\n";
}

string makeID(int sequence) {
    string id = "12";
    if (sequence < 10) id += "0";
    id += to_string(sequence);
    return id;
}

int makePriority(int k) {
    return ((k * (U + 2) + T) % 3) + 1;
}

void generateRecords(Record records[]) {
    const string names[N] = {
        "Muhammad Allah yar", "Ayesha Khan", "Bilal Ahmed", "Hassan Ali",
        "Fatima Noor", "Usman Tariq", "Zainab Iqbal", "Hamza Shah",
        "Sara Malik", "Ahmad Raza"
    };
    const string jobs[N] = {
        "DSA assignment print, 18 pages", "Lab report print, 12 pages",
        "C++ project print, 25 pages", "Lecture notes print, 8 pages",
        "Research paper print, 15 pages", "Practical file print, 20 pages",
        "Database report print, 10 pages", "Presentation handout, 6 pages",
        "Operating systems notes, 14 pages", "Final project documentation, 30 pages"
    };

    for (int i = 0; i < N; i++) {
        records[i].id = makeID(i + 1);
        records[i].name = names[i];
        records[i].detail = jobs[i];
        records[i].priority = makePriority(i + 1);
    }
}

void printRecord(const Record &r) {
    cout << "ID: " << r.id << " | Name: " << r.name
         << " | Job: " << r.detail << " | Priority: " << r.priority << "\n";
}

// ---------------- Part 1: Queue using a singly linked list ----------------
struct QueueNode {
    Record data;
    QueueNode *next;
    QueueNode(const Record &r) : data(r), next(0) {}
};

class LinkedQueue {
private:
    QueueNode *frontNode;
    QueueNode *rearNode;
    int count;
public:
    LinkedQueue() : frontNode(0), rearNode(0), count(0) {}

    bool isEmpty() const { return frontNode == 0; }
    int size() const { return count; }

    void enqueue(const Record &r) {
        QueueNode *node = new QueueNode(r);
        if (isEmpty()) frontNode = rearNode = node;
        else {
            rearNode->next = node;
            rearNode = node;
        }
        count++;
    }

    bool dequeue(Record &removed) {
        if (isEmpty()) return false;
        QueueNode *temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        delete temp;
        count--;
        if (frontNode == 0) rearNode = 0;
        return true;
    }

    bool front(Record &r) const {
        if (isEmpty()) return false;
        r = frontNode->data;
        return true;
    }

    bool rear(Record &r) const {
        if (isEmpty()) return false;
        r = rearNode->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        QueueNode *current = frontNode;
        cout << "FRONT -> ";
        while (current != 0) {
            cout << "[" << current->data.id << "]";
            if (current->next != 0) cout << " -> ";
            current = current->next;
        }
        cout << " <- REAR\n";
    }

    ~LinkedQueue() {
        Record ignored;
        while (dequeue(ignored)) {}
    }
};

void runQueuePart(const Record records[]) {
    cout << "\n========== PART 1: LINKED-LIST QUEUE (FIFO) ==========\n";
    LinkedQueue q;
    for (int i = 0; i < N; i++) q.enqueue(records[i]);
    cout << "All 10 original records inserted in arrival order.\n";
    q.display();

    for (int i = 1; i <= 3; i++) {
        Record removed, first, last;
        cout << "\nDequeue operation " << i << ":\n";
        if (q.dequeue(removed)) {
            cout << "Removed: "; printRecord(removed);
            if (q.front(first)) { cout << "Current FRONT: "; printRecord(first); }
            if (q.rear(last)) { cout << "Current REAR : "; printRecord(last); }
            cout << "Current queue size: " << q.size() << "\n";
            q.display();
        }
    }

    cout << "\nNow removing remaining records to demonstrate the empty condition.\n";
    Record removed;
    while (q.dequeue(removed)) cout << "Removed " << removed.id << "\n";
    cout << "Queue empty? " << (q.isEmpty() ? "YES" : "NO") << "\n";
    cout << "Attempting one more dequeue on the empty queue:\n";
    if (!q.dequeue(removed)) cout << "Cannot dequeue: queue is empty.\n";
}

// ---------------- Part 2: Stable priority queue using sorted linked list ----------------
struct PriorityNode {
    Record data;
    PriorityNode *next;
    PriorityNode(const Record &r) : data(r), next(0) {}
};

class SortedPriorityQueue {
private:
    PriorityNode *head;
public:
    SortedPriorityQueue() : head(0) {}
    bool isEmpty() const { return head == 0; }

    void insert(const Record &r) {
        PriorityNode *node = new PriorityNode(r);
        if (head == 0 || r.priority < head->data.priority) {
            node->next = head;
            head = node;
            return;
        }
        PriorityNode *current = head;
        // <= keeps earlier-arriving equal-priority records before the new record.
        while (current->next != 0 && current->next->data.priority <= r.priority)
            current = current->next;
        node->next = current->next;
        current->next = node;
    }

    bool removeHighest(Record &r) {
        if (head == 0) return false;
        PriorityNode *temp = head;
        r = temp->data;
        head = head->next;
        delete temp;
        return true;
    }

    void display() const {
        if (head == 0) { cout << "Priority queue is empty.\n"; return; }
        PriorityNode *current = head;
        cout << "HEAD -> ";
        while (current != 0) {
            cout << "[" << current->data.id << ":P" << current->data.priority << "]";
            if (current->next != 0) cout << " -> ";
            current = current->next;
        }
        cout << "\n";
    }

    ~SortedPriorityQueue() {
        Record ignored;
        while (removeHighest(ignored)) {}
    }
};

void runPriorityQueuePart(const Record records[]) {
    cout << "\n========== PART 2: SORTED-LINKED-LIST PRIORITY QUEUE ==========\n";
    SortedPriorityQueue pq;
    for (int i = 0; i < N; i++) {
        cout << "\nInsert "; printRecord(records[i]);
        pq.insert(records[i]);
        cout << "Priority queue after insertion: ";
        pq.display();
    }

    cout << "\nServing order (priority 1, then 2, then 3; ties keep arrival order):\n";
    Record served;
    int position = 1;
    while (pq.removeHighest(served)) {
        cout << position++ << ". "; printRecord(served);
    }
}

// ---------------- Part 3: Deque using a doubly linked list ----------------
struct DequeNode {
    Record data;
    DequeNode *prev;
    DequeNode *next;
    DequeNode(const Record &r) : data(r), prev(0), next(0) {}
};

class LinkedDeque {
private:
    DequeNode *frontNode;
    DequeNode *rearNode;
public:
    LinkedDeque() : frontNode(0), rearNode(0) {}
    bool isEmpty() const { return frontNode == 0; }

    void insertFront(const Record &r) {
        DequeNode *node = new DequeNode(r);
        if (isEmpty()) frontNode = rearNode = node;
        else {
            node->next = frontNode;
            frontNode->prev = node;
            frontNode = node;
        }
    }

    void insertRear(const Record &r) {
        DequeNode *node = new DequeNode(r);
        if (isEmpty()) frontNode = rearNode = node;
        else {
            node->prev = rearNode;
            rearNode->next = node;
            rearNode = node;
        }
    }

    bool deleteFront(Record &r) {
        if (isEmpty()) return false;
        DequeNode *temp = frontNode;
        r = temp->data;
        frontNode = frontNode->next;
        if (frontNode != 0) frontNode->prev = 0;
        else rearNode = 0;
        delete temp;
        return true;
    }

    bool deleteRear(Record &r) {
        if (isEmpty()) return false;
        DequeNode *temp = rearNode;
        r = temp->data;
        rearNode = rearNode->prev;
        if (rearNode != 0) rearNode->next = 0;
        else frontNode = 0;
        delete temp;
        return true;
    }

    void display() const {
        if (isEmpty()) { cout << "Deque is empty.\n"; return; }
        DequeNode *current = frontNode;
        cout << "FRONT <-> ";
        while (current != 0) {
            cout << "[" << current->data.id << "]";
            if (current->next != 0) cout << " <-> ";
            current = current->next;
        }
        cout << " <-> REAR\n";
    }

    ~LinkedDeque() {
        Record ignored;
        while (deleteFront(ignored)) {}
    }
};

void runDequePart(const Record records[]) {
    cout << "\n========== PART 3: DEQUE (DOUBLY LINKED LIST) ==========\n";
    LinkedDeque dq;
    for (int i = 0; i < N; i++) {
        cout << "Insert original record at REAR: " << records[i].id << "\n";
        dq.insertRear(records[i]);
        dq.display();
    }

    Record vip;
    vip.id = "1299";
    vip.name = STUDENT_NAME + " (VIP)";
    vip.detail = "VIP urgent laboratory print request";
    vip.priority = 1;
    cout << "\nInsert VIP record at FRONT: "; printRecord(vip);
    dq.insertFront(vip);
    dq.display();

    Record removed;
    cout << "\nDelete the most recently arrived original record from REAR:\n";
    if (dq.deleteRear(removed)) { printRecord(removed); dq.display(); }

    cout << "\nDemonstrate deletion from FRONT:\n";
    if (dq.deleteFront(removed)) { printRecord(removed); dq.display(); }

    cout << "\nDemonstrate deletion from REAR:\n";
    if (dq.deleteRear(removed)) { printRecord(removed); dq.display(); }
}

// ---------------- Part 4: Linear and binary search on arrays ----------------
void copyRecords(const Record source[], Record target[]) {
    for (int i = 0; i < N; i++) target[i] = source[i];
}

int linearSearch(const Record a[], const string &target, int &comparisons) {
    comparisons = 0;
    for (int i = 0; i < N; i++) {
        comparisons++;
        if (a[i].id == target) return i;
    }
    return -1;
}

void bubbleSortByID(Record a[]) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (a[j].id > a[j + 1].id) {
                Record temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

int binarySearch(const Record a[], const string &target, int &comparisons) {
    int low = 0, high = N - 1;
    comparisons = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;
        cout << "low=" << low << ", mid=" << mid << ", high=" << high
             << " | middle ID=" << a[mid].id << "\n";
        if (a[mid].id == target) return mid;
        if (a[mid].id < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void runSearchPart(const Record original[]) {
    cout << "\n========== PART 4: ARRAY SEARCHING ==========\n";
    const string existingID = "1203";
    const string missingID = "1200";
    int comparisons, result;

    cout << "\nA. LINEAR SEARCH (original unsorted array)\n";
    result = linearSearch(original, existingID, comparisons);
    cout << "Search " << existingID << ": " << (result >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";
    result = linearSearch(original, missingID, comparisons);
    cout << "Search " << missingID << ": " << (result >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";

    Record sorted[N];
    copyRecords(original, sorted);
    bubbleSortByID(sorted);
    cout << "\nSorted array by record ID:\n";
    for (int i = 0; i < N; i++) cout << sorted[i].id << (i == N - 1 ? "\n" : "  ");

    cout << "\nB. BINARY SEARCH (sorted array only)\n";
    cout << "Trace for existing ID " << existingID << ":\n";
    result = binarySearch(sorted, existingID, comparisons);
    cout << "Result: " << (result >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";

    cout << "\nTrace for missing ID " << missingID << ":\n";
    result = binarySearch(sorted, missingID, comparisons);
    cout << "Result: " << (result >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";
}

int main() {
    showBanner();
    cout << "Assigned system: UNIVERSITY LABORATORY PRINTER QUEUE\n";
    cout << "Personalized values: RR=" << RR << ", T=" << T << ", U=" << U
         << ", N=" << N << "\n";

    Record records[N];
    generateRecords(records);

    cout << "\nGenerated records and priorities:\n";
    for (int i = 0; i < N; i++) printRecord(records[i]);

    runQueuePart(records);
    runPriorityQueuePart(records);
    runDequePart(records);
    runSearchPart(records);

    cout << "\nAssignment 3 practical tasks completed.\n";
    return 0;
}
