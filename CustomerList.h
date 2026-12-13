#pragma once
#include <iostream>
using namespace std;
#include "Customer.h"
struct CustomerNode {
        Customer data;
        CustomerNode* next;
        CustomerNode(Customer c){
            data = c;
            next = nullptr;
        }
    };
class CustomerList {
private:
    CustomerNode* head;
public:
    CustomerList();
    void addCustomer(Customer customer);
    bool findCustomer(int id);
    void displayCustomers();
    bool isEmpty();
};