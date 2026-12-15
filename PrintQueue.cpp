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

// find the job then delete without change the queue
bool PrintQueue::cancelJob(int jobID) {
    if (isEmpty()) {
        cout << "No waiting jobs to cancel." << endl;
        return false;
    }
    // first find it in the circular queue
    int position = -1;
    int order = -1;
    int indx = front;
    for (int i = 0; i < count; i++) {
        if (jobs[indx].jobID == jobID) {
            position = indx;
            order = i;
            break;
        }
        indx = (indx + 1) % 20;
    }
    if (position == -1) {
        cout << "Job " << jobID << " not found in waiting queue; nothing cancelled." << endl;
        return false;
    }
    // بنسحب اللي بعدها كله خطوه لورا عشان الترتيب يفضل زي ما هو
    int current = position;
    for (int i = order; i < count - 1; i++) {
        int nextIndex = (current + 1) % 20;
        jobs[current] = jobs[nextIndex];
        current = nextIndex;
    }
    //The rear moves back one step, 
    //the count decreases,
    //and the front remains in its original position.
    rear = (rear - 1 + 20) % 20;
    count--;
    cout << "Job " << jobID << " cancelled." << endl;
    return true;
}
