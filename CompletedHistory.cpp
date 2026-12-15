#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <ctime>
using namespace std;
#include "CompletedHistory.h"

CompletedHistory::CompletedHistory(){
    head = nullptr;
    tail = nullptr;
    counter = 0;
}

// بيمسح النودز من الاول لاخر القايمه
CompletedHistory::~CompletedHistory(){
    HistoryNode* current = head;
    while(current != nullptr){
        HistoryNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    counter = 0;
}

bool CompletedHistory::isEmpty(){
    return head == nullptr;
}

// insert at the tail
void CompletedHistory::addCompletedJob(PrintQueue::PrintJob job){
    HistoryNode* hn = new HistoryNode(job);

    time_t now = time(0);          // الوقت دلوقتي كرقم
    hn->time_1 = ctime(&now); // نحوله لنص ونخزنه في النودة
    hn->time_1.pop_back();    // نشيل آخر حرف (سطر جديد \n) اللي ctime بتزوده

    if(head == nullptr){
        head = hn;
        tail = hn;
    }
    else{
        tail->next = hn;
        hn->previous = tail;
        tail = hn;
    }
    counter++;
}

int CompletedHistory::get_count(){
    return counter;
}

void CompletedHistory::printForward(ServiceManager& sm){
    if(isEmpty()){
        cout << "No completed jobs." << endl;
        return;
    }
    cout << "Completed history: oldest first" << endl;
    HistoryNode* n = head;
    while(n != nullptr){
        cout << n->data.jobID << " | Customer " << n->data.customerID
             << " | " << sm.getServiceName(n->data.serviceID) << " | "
             << n->data.pages;
        if(n->data.pages == 1){
            cout << " page";
        }
        else{
            cout << " pages";
        }
        cout << " | EGP " << n->data.total
             << " | " << n->time_1 << endl;
        n = n->next;
    }
}

void CompletedHistory::printBackward(ServiceManager& sm){
    if(isEmpty()){
        cout << "No completed jobs." << endl;
        return;
    }
    cout << "Completed history: newest first" << endl;
    HistoryNode* t = tail;
    while(t != nullptr){
        cout << t->data.jobID << " | Customer " << t->data.customerID
             << " | " << sm.getServiceName(t->data.serviceID) << " | "
             << t->data.pages;
        if(t->data.pages == 1){
            cout << " page";
        }
        else{
            cout << " pages";
        }
        cout << " | EGP " << t->data.total
             << " | " << t->time_1 << endl;
        t = t->previous;
    }
}
