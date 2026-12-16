#ifndef DELIVERY_ORDER_H
#define DELIVERY_ORDER_H

#include "Order.h"
using namespace std;

class DeliveryOrder: public Order{
private:
    string userAddress;
public:
    DeliveryOrder(){
        userAddress="";
    }

    string getType() override{
        return "Delivery";
    }

    void setAddress(const string& addr){
        this->userAddress=addr;
    } 

    string getAddress(){
        return this->userAddress;
    }
};

#endif