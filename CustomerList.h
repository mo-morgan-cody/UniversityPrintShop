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
    ~CustomerList();                              // بيمسح كل النودز عشان مفيش حاجه تفضل في الميموري
    void addCustomer(Customer customer);
    bool findCustomer(int id);                    // بتدور وبس من غير ما تطبع حاجه
    bool getCustomer(int id, Customer& result);   // بتدور وتاخد العميل وتحطه في result
    void displayCustomers();
    bool isEmpty();
};
