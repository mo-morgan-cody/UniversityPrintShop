#pragma once

#include "PrintQueue.h"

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