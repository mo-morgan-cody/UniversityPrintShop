#include <iostream>
#include <ctime>
using namespace std;
#include "CompletedHistory.h"

// بناخد التاريخ والوقت من ساعه الجهاز ونحطهم في النص
static void getCurrentDateTime(char* buffer, int size){
    time_t now = time(0);
    struct tm* local = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M", local);
}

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
    getCurrentDateTime(hn->completedAt, 20);   // بنحط الوقت جوه النوده نفسها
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
             << " | " << n->completedAt << endl;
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
             << " | " << t->completedAt << endl;
        t = t->previous;
    }
}
