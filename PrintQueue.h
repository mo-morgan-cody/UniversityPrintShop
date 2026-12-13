#pragma once
#include <iostream>
using namespace std;

class PrintQueue {
public:
    struct PrintJob {
        int jobID;
        int customerID;
        int serviceID;
        int pages;
        double unitPrice;
        double total;
    };

private:
    PrintJob jobs[20];
    int front;
    int rear;
    int count;
public:
    PrintQueue();
    void enqueue(PrintJob job);
    PrintJob dequeue();
    void displayQueue();
    bool isFull();
    bool isEmpty();
};
