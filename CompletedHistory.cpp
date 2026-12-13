#include <iostream>
using namespace std;

#include "CompletedHistory.h"
CompletedHistory::CompletedHistory(){
    head = nullptr;
    tail = nullptr;
    counter = 0;
}
// Check if History is Empty
bool CompletedHistory::isEmpty()
{
    return head == nullptr;
}
//insert last to the list
void CompletedHistory::addCompletedJob(PrintQueue::PrintJob job){
    HistoryNode *hn = new HistoryNode(job);
    if(head == nullptr){
        head = hn;
        tail = hn;
    }
    // hn->next = head;
    // head = hn;
    // hn = head;
    tail->next = hn;
    hn->previous = tail;
    tail = hn;
    counter++;
}
//store number of stored completed jobs
int CompletedHistory::get_count(){
    return counter;
}
//print list forward
void CompletedHistory::printForward(){
    if(isEmpty()){
        cout<<"No Completed Jobs to View"<<endl;
        return;
    }
    HistoryNode *n = head;
    while(n != nullptr)
    {
        cout<<"Job Id: "<<n->data.jobID<<endl;
        cout<<"Customer Id: "<< n->data.customerID <<endl;
        n = n->next;
    }
}
//print from backward
void CompletedHistory::printBackward(){
    if(isEmpty()){
        cout<<"No Completed Jobs to View"<<endl;
        return;
    }
    HistoryNode *t = tail;
    while(t != nullptr)
    {
        cout<<"Job Id: "<<t->data.jobID<<endl;
        cout<<"Customer Id: "<< t->data.customerID <<endl;
        t = t->previous;
    }
}
