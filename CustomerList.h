#pragma once
#include <iostream>
using namespace std;
#include "Customer.h"

class CustomerList {
private:
    struct CustomerNode {
        Customer data;
        CustomerNode* next;
    };

    CustomerNode* head;

public:
    void addCustomer(Customer customer);
    bool findCustomer(int id);
    void displayCustomers();
    bool isEmpty();
};