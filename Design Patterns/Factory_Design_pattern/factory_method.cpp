#include <iostream>
using namespace std;

//-----Product interface-----
class Burger{
public:
    virtual void CookBurger()=0;
    virtual ~Burger() {};
};

// -----Product A-----  concrete class
class BasicBurger:public Burger{
public:
    void CookBurger() override{
        cout<<"Cooking Basic Burger......\n";
    }
};

class StandardBurger:public Burger{
public:
    void CookBurger() override{
        cout<<"Cooking Standard Burger......\n";
    }
};

class PremiumBurger:public Burger{
public:
    void CookBurger() override{
        cout<<"Cooking Premium Burger......\n";
    }
};

//-----Product B-----  concrete class
class BasicWheatBurger:public Burger{
public:
    void CookBurger() override{
        cout<<"Cooking Basic Wheat Burger......\n";
    }
};

class StandardWheatBurger:public Burger{
public:
    void CookBurger() override{
        cout<<"Cooking Standard Wheat Burger......\n";
    }
};

class PremiumWheatBurger:public Burger{
public:
    void CookBurger() override{
        cout<<"Cooking Premium Wheat Burger.......\n";
    }
};


//-----Factory Interface------
class Factory{
public:
    virtual Burger* order(string& str)=0;
    virtual ~Factory() {}
};

//-----Concrete Factory A------
class NormalShop:public Factory{
public:
    Burger* order(string& str) override{
        if(str=="Basic"){
            return new BasicBurger();
        }else if(str=="Standard"){
            return new StandardBurger();
        }else if(str=="Premium"){
            return new PremiumBurger();
        }else{
            throw "Invalid Burger Order....\n";
            return nullptr;
        }
    }
};

//------Concrete Factory B------
class PremiumShop:public Factory{
public:
    Burger* order(string& str) override{
        if(str=="Basic"){
            return new BasicWheatBurger();
        }else if(str=="Standard"){
            return new StandardWheatBurger();
        }else if(str=="Premium"){
            return new PremiumWheatBurger();
        }else{
            throw "Invalid Burger Order.....\n";
            return nullptr;
        }
    }
};

int main(){
    string type="Basic";
    
    Factory* f=new NormalShop();
    Burger* burger=f->order(type);
    burger->CookBurger();

    Factory* f1=new PremiumShop();
    Burger* b1=f1->order(type);
    b1->CookBurger();
}

