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
//search for a customer
bool CustomerList::findCustomer(int id){
    CustomerNode* s = head;
    while(s != nullptr){
        if(s->data.id == id){
            cout<<"Customer Name Is: "<<s->data.name<<endl;
            return true;
        }
        s = s->next;
    }
    return false;
}

// inserting last customer
void CustomerList::addCustomer(Customer c){
    // Check if Customer ID already exists
    if(findCustomer(c.id)){
        cout << "Customer ID already exists!" << endl;
        return;
    }
    // creating new node
    CustomerNode* c0 = new CustomerNode(c);
    if(isEmpty()){
        head = c0;
    }
    else{
        CustomerNode* s = head;

        while(s->next != nullptr){
            s = s->next;
        }
        s->next = c0;
    }
    cout << "Customer Added Successfully!" << endl;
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