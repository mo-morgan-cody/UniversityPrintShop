#pragma once

#include "PrintQueue.h"
#include <iostream>
using namespace std;
class CompletedHistory {
private:
    struct HistoryNode {
        PrintQueue::PrintJob data; 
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
    int counter = 0;
    

public:
    CompletedHistory();
    void addCompletedJob(PrintQueue::PrintJob job);
    void printForward();
    void printBackward();
    bool isEmpty();
    int get_count();

};