#include<iostream>
using namespace std;

//------product 1-> Burger
class Burger{
public:
    virtual void cookBurger()=0;
    virtual ~Burger() {}
};

class BasicBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"cooking Basic Burger.....\n";
    }
};

class StandardBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"cooking Standard Burger.......\n";
    }
};

class PremiumBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"cooking Premium Burger.......\n";
    }
};

class BasicWheatBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"cooking Basic Wheat Burger......\n";
    }
};

class StandardWheatBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"cooking standard wheat Buger.......\n";
    }
};

class PremiumWheatBurger:public Burger{
public:
    void cookBurger() override{
        cout<<"cooking Premium Wheat Burger.......\n";
    }
};

//-----product 2-> Pizza
class Pizza{
public:
    virtual void cookPizza()=0;
    virtual ~Pizza() {}
};

class basicPizza:public Pizza{
public:
    void cookPizza() override{
        cout<<"cooking basic pizza......\n";
    }
};

class StandardPizza:public Pizza{
public:
    void cookPizza() override{
        cout<<"cooking standard pizza......\n";
    }
};

class PremiumPizza:public Pizza{
public:
    void cookPizza() override{
        cout<<"cooking premium pizza.......\n";
    }
};

class basicWheatPizza:public Pizza{
public:
    void cookPizza() override{
        cout<<"cooking basic wheat pizza......\n";
    }
};

class standardWheatPizza:public Pizza{
public:
    void cookPizza() override{
        cout<<"cooking Standard Wheat Pizza......\n";
    }
};

class premiumWheatPizza:public Pizza{
public:
    void cookPizza() override{
        cout<<"cooking Premium wheat pizza......\n";
    }
};

// Factory interface
class FoodFactory{
public:
    virtual Burger* getBurger(string& type)=0;
    virtual Pizza* getPizza(string& type)=0;
    virtual ~FoodFactory() {}
};

class Dominos:public FoodFactory{  // objects are created in factory
public:
    Burger* getBurger(string& type) override{
        if(type=="basic"){
            return new BasicBurger();
        }else if(type=="standard"){
            return new StandardBurger();
        }else if(type=="premium"){
            return new PremiumBurger();
        }else{
            throw "Invalid Burger Order.....\n";
            return nullptr;
        }
    }

    Pizza* getPizza(string& type) override{
        if(type=="basic"){
            return new basicPizza();
        }else if(type=="standard"){
            return new StandardPizza();
        }else if(type=="premium"){
            return new PremiumPizza();
        }else{
            throw "Invalid Pizza Order......\n";
            return nullptr;
        }
    }
};


class PizzaHut:public FoodFactory{
public:
    Burger* getBurger(string& type) override{
        if(type=="basic"){
            return new BasicWheatBurger();
        }else if(type=="standard"){
            return new StandardWheatBurger();
        }else if(type=="premium"){
            return new PremiumWheatBurger();
        }else{
            throw "Invalid Burger Order.....\n";
        }
    }

    Pizza* getPizza(string& type) override{
        if(type=="basic"){
            return new basicWheatPizza();
        }else if(type=="standard"){
            return new standardWheatPizza();
        }else if(type=="premium"){
            return new premiumWheatPizza();
        }else {
            throw "Invalid pizza order.....\n";
            return nullptr;
        }
    }
};


int main(){
    string type1="basic";
    string type2="premium";
    // Order from Dominos
    Dominos* d1=new Dominos();

    Burger* b1=d1->getBurger(type1);
    b1->cookBurger();

    Pizza* p1=d1->getPizza(type2);
    p1->cookPizza();

    // Order from PizzaHut
    PizzaHut* h1=new PizzaHut();

    Burger* b2=h1->getBurger(type1);
    b2->cookBurger();

    Pizza* p2=h1->getPizza(type2);
    p2->cookPizza();
}