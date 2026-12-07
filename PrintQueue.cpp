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
bool PrintQueue::isFull(){
    return count == 20;
}
//chick if the queue is full
bool PrintQueue::isEmpty(){
    return count == 20;
}
//insert last jop
void PrintQueue::enqueue(PrintJob job){
    if(isFull()){
        cout << "Sorry, the print shop is at full capacity (20 jobs waiting).\n";        return;
    }
    else{
        rear = (rear + 1) % 20;
        jobs[rear] = job;
        count++;
        cout << "Job added to waiting list \nthank you !";
    }
}
//delete the first jop
void PrintQueue::dequeue(){
    //variable used to keep a copy from the jop befor changing the front place
    PrintJob tempjop ;
    if(isEmpty){
        cout<<"no jop added to delete!"<<endl;
        return;
    }
    else{
            tempjop = jobs[front];
            front = (front + 1) % 20;
            count--;
    }
}