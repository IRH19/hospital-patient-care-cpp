#ifndef DATASTRUCTURES_H_INCLUDED
#define DATASTRUCTURES_H_INCLUDED

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
using namespace std;

// ===== DATA MODELS (STRUCTS) =====

// Struct for Medical Supply information
struct Supply {
    string type;
    int quantity;
    string batchNumber;
    string dateAdded;
};

// Struct for Emergency case information
struct Emergency {
    string patientName;
    string emergencyType;
    int priorityLevel;  // 1=Critical, 2=Urgent, 3=Non-urgent
    string timestamp;
};

// Struct for Ambulance information
struct Ambulance {
    string ambulanceID;
    string driverName;
    string status;
};

// Struct for Patient information
struct Patient {
    string patientID;
    string patientName;
    string conditionType;
    string admissionDate;
};


// ===== SUPPLY STACK DATA STRUCTURE =====
// Used for Medical Supply Management (LIFO - Last In First Out)

class SupplyStack {
private:
    Supply* data;
    int top;
    int capacity;

public:
    SupplyStack(int size = 100) {
        capacity = size;
        data = new Supply[capacity];
        top = -1;
    }

    ~SupplyStack() {
        delete[] data;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == capacity - 1;
    }

    bool push(Supply item) {
        if (isFull()) return false;
        data[++top] = item;
        return true;
    }

    bool pop(Supply& item) {
        if (isEmpty()) return false;
        item = data[top--];
        return true;
    }

    bool peek(Supply& item) {
        if (isEmpty()) return false;
        item = data[top];
        return true;
    }

    int size() {
        return top + 1;
    }

    Supply getAt(int index) {
        return data[index];
    }

    int getTop() {
        return top;
    }
};


// ===== EMERGENCY PRIORITY QUEUE DATA STRUCTURE =====
// Used for Emergency Management (Higher priority served first)

class EmergencyPriorityQueue {
private:
    Emergency* data;
    int rear;
    int capacity;
    int count;

    // Helper functions for heap operations
    int parent(int i) {
        return (i - 1) / 2;
    }

    int leftChild(int i) {
        return 2 * i + 1;
    }

    int rightChild(int i) {
        return 2 * i + 2;
    }

    void swap(int i, int j) {
        Emergency temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }

public:
    EmergencyPriorityQueue(int size = 100) {
        capacity = size;
        data = new Emergency[capacity];
        rear = -1;
        count = 0;
    }

    ~EmergencyPriorityQueue() {
        delete[] data;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == capacity;
    }

    bool enqueue(Emergency item) {
        if (isFull()) return false;

        data[++rear] = item;
        count++;

        // Bubble up based on priority (lower number = higher priority)
        int current = rear;
        while (current > 0) {
            int parentIdx = parent(current);
            if (data[current].priorityLevel < data[parentIdx].priorityLevel) {
                swap(current, parentIdx);
                current = parentIdx;
            } else {
                break;
            }
        }
        return true;
    }

    bool dequeue(Emergency& item) {
        if (isEmpty()) return false;

        item = data[0];
        data[0] = data[rear--];
        count--;

        // Heapify down
        int current = 0;
        while (leftChild(current) <= rear) {
            int smallerChild = leftChild(current);
            int rightIdx = rightChild(current);

            if (rightIdx <= rear && data[rightIdx].priorityLevel < data[smallerChild].priorityLevel) {
                smallerChild = rightIdx;
            }

            if (data[current].priorityLevel > data[smallerChild].priorityLevel) {
                swap(current, smallerChild);
                current = smallerChild;
            } else {
                break;
            }
        }
        return true;
    }

    bool peek(Emergency& item) {
        if (isEmpty()) return false;
        item = data[0];
        return true;
    }

    int size() {
        return count;
    }

    Emergency getAt(int index) {
        return data[index];
    }

    int getRear() {
        return rear;
    }
};


// ===== AMBULANCE CIRCULAR QUEUE DATA STRUCTURE =====
// Used for Ambulance Scheduling (Round-robin rotation)

class AmbulanceCircularQueue {
private:
    Ambulance* data;
    int front;
    int rear;
    int capacity;
    int count;

public:
    AmbulanceCircularQueue(int size = 10) {
        capacity = size;
        data = new Ambulance[capacity];
        front = 0;
        rear = -1;
        count = 0;
    }

    ~AmbulanceCircularQueue() {
        delete[] data;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == capacity;
    }

    bool enqueue(Ambulance item) {
        if (isFull()) return false;
        rear = (rear + 1) % capacity;
        data[rear] = item;
        count++;
        return true;
    }

    bool dequeue(Ambulance& item) {
        if (isEmpty()) return false;
        item = data[front];
        front = (front + 1) % capacity;
        count--;
        return true;
    }

    bool peek(Ambulance& item) {
        if (isEmpty()) return false;
        item = data[front];
        return true;
    }

    // Rotate: move front ambulance to back
    bool rotate() {
        if (isEmpty()) return false;
        Ambulance item;
        dequeue(item);
        enqueue(item);
        return true;
    }

    int size() {
        return count;
    }

    Ambulance getAt(int index) {
        int actualIndex = (front + index) % capacity;
        return data[actualIndex];
    }

    int getFront() {
        return front;
    }

    int getRear() {
        return rear;
    }
};


// ===== PATIENT QUEUE DATA STRUCTURE =====
// Used for Patient Admission (FIFO - First In First Out)

class PatientQueue {
private:
    Patient* data;
    int front;
    int rear;
    int capacity;
    int count;

public:
    PatientQueue(int size = 100) {
        capacity = size;
        data = new Patient[capacity];
        front = 0;
        rear = -1;
        count = 0;
    }

    ~PatientQueue() {
        delete[] data;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == capacity;
    }

    bool enqueue(Patient item) {
        if (isFull()) return false;
        rear = (rear + 1) % capacity;
        data[rear] = item;
        count++;
        return true;
    }

    bool dequeue(Patient& item) {
        if (isEmpty()) return false;
        item = data[front];
        front = (front + 1) % capacity;
        count--;
        return true;
    }

    bool peek(Patient& item) {
        if (isEmpty()) return false;
        item = data[front];
        return true;
    }

    int size() {
        return count;
    }

    // Get patient at specific index in queue order (for viewing and saving)
    Patient getAt(int index) {
        int actualIndex = (front + index) % capacity;
        return data[actualIndex];
    }
};


#endif // DATASTRUCTURES_H_INCLUDED
