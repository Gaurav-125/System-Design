#ifndef CREDIT_CARD_PAYMENT_STRATEGY
#define CREDIT_CARD_PAYMENT_STRATEGY

#include<iostream>
#include<string>
#include<iomanip>
#include "PaymentStrategy.h"

class CreditCardPaymentStrategy: public PaymentStrategy{
private:
    string CardNumber;
public:
    CreditCardPaymentStrategy(const string& number){
        CardNumber=number;
    }

    void pay(double amount=0) override{
        cout<<"Paid amount "<<amount<<" using Credit Card: "<<CardNumber<<'\n';
    }
};

#endif