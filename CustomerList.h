#pragma once
#include <iostream>
#include <string>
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
    ~CustomerList();                              // destructor: بيمسح كل الـ nodes
    void addCustomer(Customer customer);
    bool findCustomer(int id);                    // بتدوّر من غير ما تطبع حاجة
    bool getCustomer(int id, Customer& result);   // بتدوّر وتنسخ العميل في result
    void displayCustomers();
    bool isEmpty();
};
