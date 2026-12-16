#ifndef UPI_PAYMENT_STRATEGY
#define UPI_PAYMENT_STRATEGY

#include<iostream>
#include<string>
#include "PaymentStrategy.h"

using namespace std;

class UPIpaymentStrategy: public PaymentStrategy{
private:
    string UpiId;
public:
    UPIpaymentStrategy(const string& id){
        UpiId=id;
    }

    void pay(double amount) override{
        cout<<"Paid amount "<<amount<<" using UPI "<<UpiId<<'\n';
    }
};

#endif