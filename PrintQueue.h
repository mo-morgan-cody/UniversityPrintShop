#pragma once
#include <iostream>
#include "ServiceManager.h"
using namespace std;

class PrintQueue {
public:
    struct PrintJob {
        int jobID;
        int customerID;
        int serviceID;
        int pages;
        int unitPrice;   // سعر الصفحه وقت ما سجلنا الشغل
        int total;       // pages * unitPrice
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
    void displayQueue(ServiceManager& sm);
    bool cancelJob(int jobID);      // بتشيل الـ job من نص الطابور وبترجع true لو اتشالت
    bool isFull();
    bool isEmpty();
};
