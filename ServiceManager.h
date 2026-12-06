#pragma once

#include <string>
using namespace std;

struct Service {
    int serviceID;
    string serviceName;
    double pricePerPage;
};

struct PriceChange {
    int serviceID;
    double previousPrice;
};