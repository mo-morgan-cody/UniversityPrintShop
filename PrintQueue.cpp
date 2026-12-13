#include <iostream>
using namespace std;
#include "PrintQueue.h"
//constractor
PrintQueue::PrintQueue(){
    rear = -1;
    front = 0;
    count = 0;
}
//chick if the queue is full
bool PrintQueue::isFull() {
    return count == 20;
}
//chick if the queue is full
bool PrintQueue::isEmpty() {
    return count == 0;
}
//insert last jop
void PrintQueue::enqueue(PrintJob job){
    if(isFull()){
        cout << "Sorry, the print shop is at full capacity (20 jobs waiting ya king).\n";        return;
    }
    else{
        rear = (rear + 1) % 20;
        jobs[rear] = job;
        count++;
        cout << "Job added to waiting list \nthank you !";
    }
}
//delete the first jop
PrintQueue::PrintJob PrintQueue::dequeue() {

    if (isEmpty()) {
        cout << "No wating job to delete!" << endl;
        return PrintJob{};
    }

    PrintJob tempJob = jobs[front];

    front = (front + 1) % 20;
    count--;

    return tempJob;
}
void PrintQueue::displayQueue() {

    if (isEmpty()) {
        cout << "No wating jobs to display!" << endl;
        return;
    }

    int indx = front;

    for (int i = 0; i < count; i++) {

        cout << "Job ID: " << jobs[indx].jobID << endl;
        cout << "Customer ID: " << jobs[indx].customerID << endl;
        cout << "Service ID: " << jobs[indx].serviceID << endl;
        cout << "Pages: " << jobs[indx].pages << endl;
        cout << "Total: " << jobs[indx].total << " EGP" << endl;

        cout << "------------------------" << endl;

        indx = (indx + 1) % 20;
    }
}