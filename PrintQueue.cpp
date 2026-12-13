#include <iostream>
using namespace std;
#include "PrintQueue.h"

PrintQueue::PrintQueue(){
    rear = -1;
    front = 0;
    count = 0;
}

bool PrintQueue::isFull(){
    return count == 20;
}

bool PrintQueue::isEmpty(){
    return count == 0;
}

void PrintQueue::enqueue(PrintJob job){
    if(isFull()){
        cout << "Queue is full; job not added." << endl;
        return;
    }
    rear = (rear + 1) % 20;
    jobs[rear] = job;
    count++;
}

PrintQueue::PrintJob PrintQueue::dequeue() {
    if (isEmpty()) {
        cout << "No waiting jobs to process." << endl;
        return PrintJob{};
    }
    PrintJob tempJob = jobs[front];
    front = (front + 1) % 20;
    count--;
    return tempJob;
}

void PrintQueue::displayQueue(ServiceManager& sm) {
    if (isEmpty()) {
        cout << "No waiting jobs." << endl;
        return;
    }
    cout << "Waiting jobs: " << count << endl;
    int indx = front;
    for (int i = 0; i < count; i++) {
        cout << jobs[indx].jobID << " | Customer " << jobs[indx].customerID
             << " | " << sm.getServiceName(jobs[indx].serviceID) << " | "
             << jobs[indx].pages;
        if(jobs[indx].pages == 1){
            cout << " page";
        }
        else{
            cout << " pages";
        }
        cout << " | EGP " << jobs[indx].unitPrice
             << " | EGP " << jobs[indx].total << endl;
        indx = (indx + 1) % 20;
    }
}
