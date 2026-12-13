#include "CustomerList.h"
#include <iostream>
using namespace std;

// constructor
CustomerList::CustomerList(){
    head = nullptr;
}

// destructor: بيمشي على القائمة ويعمل delete لكل node
CustomerList::~CustomerList(){
    CustomerNode* current = head;
    while(current != nullptr){
        CustomerNode* nextNode = current->next;   // نحفظ اللي بعده قبل المسح
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

bool CustomerList::isEmpty(){
    return head == nullptr;
}

// search (silent)
bool CustomerList::findCustomer(int id){
    CustomerNode* s = head;
    while(s != nullptr){
        if(s->data.id == id){
            return true;
        }
        s = s->next;
    }
    return false;
}

// search and copy the customer into result
bool CustomerList::getCustomer(int id, Customer& result){
    CustomerNode* s = head;
    while(s != nullptr){
        if(s->data.id == id){
            result = s->data;
            return true;
        }
        s = s->next;
    }
    return false;
}

// insert at the end
void CustomerList::addCustomer(Customer c){
    if(findCustomer(c.id)){
        cout << "Customer ID already exists." << endl;
        return;
    }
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
    cout << "Customer registered successfully." << endl;
}

void CustomerList::displayCustomers(){
    if(isEmpty()){
        cout << "No customers registered." << endl;
        return;
    }
    CustomerNode* s = head;
    while(s != nullptr){
        cout << s->data.id << " | " << s->data.name << endl;
        s = s->next;
    }
}
