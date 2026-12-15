#pragma once
#include "ServiceManager.h"
#include "PrintQueue.h"
#include <iostream>
using namespace std;

class CompletedHistory {
private:
    struct HistoryNode {
        PrintQueue::PrintJob data;
        char completedAt[20];          // تاريخ ووقت ما خلصنا الشغل زي 2026-12-15 06:20
        HistoryNode* previous;
        HistoryNode* next;
        HistoryNode(PrintQueue::PrintJob value){
            data = value;
            completedAt[0] = '\0';    // فاضيه لحد ما نحط فيها الوقت
            previous = nullptr;
            next = nullptr;
        }
    };

    HistoryNode* head;
    HistoryNode* tail;
    int counter;

public:
    CompletedHistory();
    ~CompletedHistory();                       // destructor
    void addCompletedJob(PrintQueue::PrintJob job);
    void printForward(ServiceManager& sm);
    void printBackward(ServiceManager& sm);
    bool isEmpty();
    int get_count();
};
