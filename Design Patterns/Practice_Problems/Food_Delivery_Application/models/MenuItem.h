#ifndef MENUITEM_H
#define MENUITEM_H

#include<iostream>
#include<string>

using namespace std;

class MenuItem{
private:
    string code;
    string name;
    int price;
public:
    MenuItem(const string& code,string name,int price){
        this->code=code;
        this->name=name;
        this->price=price;
    }

    string getCode(){
        return this->code;
    }

    void setCode(int code){
        this->code=code;
    }

    string getName(){
        return this->name;
    }

    void setName(string name){
        this->name=name;
    }

    int getPrice(){
        return this->price;
    }

    void setPrice(int price){
        this->price=price;
    }
};

#endif