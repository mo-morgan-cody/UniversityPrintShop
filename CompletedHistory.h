#pragma once

#include "PrintQueue.h"
#include <iostream>
using namespace std;
class CompletedHistory {
private:
    struct HistoryNode {
        PrintJob data;
        HistoryNode* previous;
        HistoryNode* next;
    };

    HistoryNode* head;
    HistoryNode* tail;

public:
    void addCompletedJob(PrintJob job);
    void printForward();
    void printBackward();
    bool isEmpty();

};