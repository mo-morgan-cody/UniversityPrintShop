#pragma once
#include "ServiceManager.h"
#include "PrintQueue.h"
#include <iostream>
using namespace std;

class CompletedHistory {
private:
    struct HistoryNode {
    PrintQueue::PrintJob data;
    string time_1;            // الوقت اللي خلصنا فيه الشغل
    HistoryNode* previous;
    HistoryNode* next;
    HistoryNode(PrintQueue::PrintJob value){
        data = value;
        previous = nullptr;
        next = nullptr;
    }
};

    HistoryNode* head;
    HistoryNode* tail;
    int counter;

public:
    CompletedHistory();
    ~CompletedHistory(); // destructor
    void addCompletedJob(PrintQueue::PrintJob job);
    void printForward(ServiceManager& sm);
    void printBackward(ServiceManager& sm);
    bool isEmpty();
    int get_count();
};
