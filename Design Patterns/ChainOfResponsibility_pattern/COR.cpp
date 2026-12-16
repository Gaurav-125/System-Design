#include<iostream>
using namespace std;

class MoneyHandler{
protected:
    MoneyHandler* nextHandler;
public:
    MoneyHandler(){
        nextHandler=nullptr;
    }

    void setNextHandler(MoneyHandler* next){
        nextHandler=next;
    }

    virtual void dispense(int amount) = 0;
};

class ThousandHandler: public MoneyHandler{
protected:
    int numNotes;
public:
    ThousandHandler(int num){
        numNotes=num;
    }

    void dispense(int amount) override{
        int notesNeeded=amount/1000;

        if(notesNeeded>numNotes){
            notesNeeded=numNotes;
            numNotes=0;
        }else{
            numNotes-=notesNeeded;
        }

        if(notesNeeded>0){
            cout<<"Dispensing "<<notesNeeded<<" X 1000 notes.\n";
        }

        int remaining = amount - (notesNeeded*1000);

        if(remaining>0){
            if(nextHandler!=nullptr) nextHandler->dispense(remaining);
            else{
                cout<<"Remaining amount "<<remaining<<" can not be fulfilled, insufficient fund in ATM\n";
            }
        }
    }
};

class FiveHundredHandler: public MoneyHandler{
protected:
    int numNotes;
public:
    FiveHundredHandler(int num){
        numNotes=num;
    }

    void dispense(int amount) override{
        int notesNeeded=amount/500;

        if(notesNeeded>numNotes){
            notesNeeded=numNotes;
            numNotes=0;
        }else{
            numNotes-=notesNeeded;
        }

        if(notesNeeded>0){
            cout<<"Dispensing "<<notesNeeded<<" X 500 notes.\n";
        }

        int remaining = amount - (notesNeeded*500);

        if(remaining>0){
            if(nextHandler!=nullptr) nextHandler->dispense(remaining);
            else{
                cout<<"Remaining amount "<<remaining<<" can not be fulfilled, insufficient fund in ATM\n";
            }
        }
    
    }
};

class TwoHundredHandler: public MoneyHandler{
protected:
    int numNotes;
public:
    TwoHundredHandler(int num){
        numNotes=num;
    }

    void dispense(int amount) override{
        int notesNeeded=amount/200;

        if(notesNeeded>numNotes){
            notesNeeded=numNotes;
            numNotes=0;
        }else{
            numNotes-=notesNeeded;
        }

        if(notesNeeded>0){
            cout<<"Dispensing "<<notesNeeded<<" X 200 notes.\n";
        }

        int remaining = amount - (notesNeeded*200);

        if(remaining>0){
            if(nextHandler!=nullptr) nextHandler->dispense(remaining);
            else{
                cout<<"Remaining amount "<<remaining<<" can not be fulfilled, insufficient fund in ATM\n";
            }
        }
    
    }
};

class HundredHandler: public MoneyHandler{
protected:
    int numNotes;
public:
    HundredHandler(int num){
        numNotes=num;
    }

    void dispense(int amount) override{
        int notesNeeded=amount/100;

        if(notesNeeded>numNotes){
            notesNeeded=numNotes;
            numNotes=0;
        }else{
            numNotes-=notesNeeded;
        }

        if(notesNeeded>0){
            cout<<"Dispensing "<<notesNeeded<<" X 100 notes.\n";
        }

        int remaining = amount - (notesNeeded*100);

        if(remaining>0){
            if(nextHandler!=nullptr) nextHandler->dispense(remaining);
            else{
                cout<<"Remaining amount "<<remaining<<" can not be fulfilled, insufficient fund in ATM\n";
            }
        }
    }
};

int main(){
    MoneyHandler* thousand=new ThousandHandler(5);
    MoneyHandler* fiveHundred=new FiveHundredHandler(10);
    MoneyHandler* twoHundred=new TwoHundredHandler(4);
    MoneyHandler* hundred=new HundredHandler(7);

    thousand->setNextHandler(fiveHundred);
    fiveHundred->setNextHandler(twoHundred);
    twoHundred->setNextHandler(hundred);

    int amount=5840;

    thousand->dispense(amount);
}