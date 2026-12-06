
#pragma once

#include <string>
using namespace std;

// 1. Customer
struct Customer {
    int id;
    string name;
};

// 2. Service
struct Service {
    int serviceID;
    string serviceName;
    double pricePerPage;
};

// 3. PrintJob
struct PrintJob {
    int jobID;
    int customerID;
    int serviceID;
    int pages;
    double unitPrice;
    double total;
};

// 4. PriceChange
struct PriceChange {
    int serviceID;
    double previousPrice;
};