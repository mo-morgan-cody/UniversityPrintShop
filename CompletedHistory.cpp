#include <iostream>
using namespace std;
#include "CompletedHistory.h"

CompletedHistory::CompletedHistory(){
    head = nullptr;
    tail = nullptr;
    counter = 0;
}

// destructor: بيمسح كل الـ nodes من head لحد النهاية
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
        cout << " | EGP " << n->data.total << endl;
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
        cout << " | EGP " << t->data.total << endl;
        t = t->previous;
    }
}
