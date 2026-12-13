#pragma once
#include "CustomerList.h"
#include <iostream>
using namespace std;
//impliminting cunstructor
CustomerList::CustomerList(){
    head = nullptr;
}
//chick if list empty
bool CustomerList::isEmpty(){
    return head == nullptr;
}
//inserting last customer
void CustomerList::addCustomer(Customer c){
    // Check if Customer ID already exists
    if(findCustomer(c.id)){
        cout << "Customer ID already exists!" << endl;
        return;
    }
    //creating new node
    CustomerNode *c0 = new CustomerNode(c);
    if(isEmpty()){
        head = c0;
    }
    else{
        CustomerNode* s = head;
    while(s->next != nullptr){
        s = s->next;
    }
    s->next = c0;
    cout<<"Customer Added Successfully!" << endl;
    }
    cout<<"Customer Added Successfully!" << endl;
}
//search for a customer
bool CustomerList::findCustomer(int id){

    if(isEmpty()){
        cout<<"No customer was added to find"<<endl;
        return false;
    }

    CustomerNode* s = head;

    while(s != nullptr){

        if(s->data.id == id){
            cout<<"Customer Found!"<<endl;
            return true;
        }

        s = s->next;
    }

    cout<<"Customer Not Found!"<<endl;
    return false;
}
void CustomerList::displayCustomers(){
    if(isEmpty()){
        cout<<"no customer was addded to display"<<endl;
        return ;
    }
    else{
        CustomerNode *s = head;
        while(s != nullptr){
            cout<<"Customer Id : "<<s->data.id<<endl;
            cout<<"Customer Name : "<<s->data.name<<endl;
            s = s->next;
        }
    }
}