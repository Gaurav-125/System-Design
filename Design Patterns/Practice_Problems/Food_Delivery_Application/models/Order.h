#ifndef ORDER_H
#define ORDER_H

#include<iostream>
#include<string>
#include<vector>
#include "User.h"
#include "Restaurant.h"
#include "MenuItem.h"
#include "../strategies/PaymentStrategy.h"
#include "../utils/TimeUtils.h"
using namespace std;

class Order{
private:
    static int nextOrderId;
    int orderId;
    User* user;
    Restaurant* restaurant;
    vector<MenuItem> items;
    PaymentStrategy* paymentStr;
    double total;
    string scheduled; 
public:
    Order(){
        user=nullptr;
        restaurant=nullptr;
        paymentStr=nullptr;
        total=0.0;
        scheduled="";
        orderId=++nextOrderId;
    }

    virtual ~Order(){
        delete paymentStr;
    }

    bool processPayment(){
        if(paymentStr){
            paymentStr->pay(total);
            return true;
        }else{
            cout<<"Choose a payment mode first......\n";
            return false;
        }
    }

    virtual string getType() = 0;

    int getOrderId() const{
        return orderId;
    }

    void setUser(User* u){
        user=u;
    }

    User* getUser(){
        return user;
    }

    void setRestaurant(Restaurant* r){
        restaurant=r;
    }

    Restaurant* getRestaurant(){
        return restaurant;
    }

    void setItems(vector<MenuItem>& item){
        items=item;
        total=0;
        for(auto &it:items){
            total+=it.getPrice();
        }
    }

    const vector<MenuItem>& getItems() const {
        return items;
    }
    
    void setPaymentStrategy(PaymentStrategy* p){
        paymentStr=p;
    }

    void setSchedule(const string& s){
        scheduled=s;
    }

    string getSchedule(){
        return scheduled;
    }

    double getTotal(){
        return total;
    }

    void setTotal(double total){
        this->total=total;
    }
};

int Order::nextOrderId=0;

#endif