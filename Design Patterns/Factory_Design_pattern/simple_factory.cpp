#include<iostream>
using namespace std;
class Burger{
public:
    virtual void cookBurger()=0;
    virtual ~Burger() {};
};

class BasicBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"Cooking Basic Burger.......\n";
    }
};

class StandardBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"Cooking Standard Burger.......\n";
    }
};

class PremiumBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"Cooking Premium Burger.......\n";
    }
};

class BurgerFactory{
public:
    Burger* prepare(string& str){
        if(str=="Basic"){
            return new BasicBurger();
        }else if(str=="Standard"){
            return new StandardBurger();
        }else if(str=="Premium"){
            return new PremiumBurger();
        }else{
            throw "Invalid Burger order....\n";
            return nullptr;
        }
    }
};

int main(){
    BurgerFactory* b = new BurgerFactory();
    string type="Standard";
    Burger* burger=b->prepare(type);
    burger->cookBurger();
}