#pragma once
#include <iostream>
using namespace std;
class ServiceManager {
public:
struct Service {
    int serviceID;
    string serviceName;
    double pricePerPage;
};

struct PriceChange {
    int serviceID;
    double previousPrice;
};

Service services[3];
PriceChange priceChanges[20];
int top;
public:
    ServiceManager();

    void displayServices();
    void updatePrice(int serviceIDv, double newPrice);
    void undoPriceChange();
    string getServiceName(int id);
    double getPrice(int id);
    bool isStackEmpty();
    bool isStackFull();
};