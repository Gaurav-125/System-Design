#ifndef USER_H
#define USER_H

#include<iostream>
#include<string>
#include "Cart.h"

using namespace std;

class User{
private:
    int userId;
    string name;
    string address;
    Cart* cart;
public:
    User(int id,string n,string address){
        userId=id;
        name=n;
        this->address=address;
        cart=new Cart();
    }

    ~User(){
        delete cart;
    }

    string getName(){
        return name;
    }

    void setName(string n){
        this->name=n;
    }

    string getAddress(){
        return this->address;
    }

    void setAddress(string add){
        this->address=add;
    }

    Cart* getCart() const{
        return cart;
    }
};

#endif