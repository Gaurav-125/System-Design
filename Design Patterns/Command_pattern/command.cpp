#include<iostream>
using namespace std;

class Command{
public:
    virtual void execute()=0;
    virtual void undo()=0;
    virtual ~Command() {}
};

class Light{
public:
    void turnOn(){
        cout<<"Light is on.\n";
    }

    void turnOff(){
        cout<<"Light is off.\n";
    }
};

class Fan{
public:
    void turnOn(){
        cout<<"Light is on.\n";
    }

    void turnOff(){
        cout<<"Light is off.\n";
    }
};

class LightCommand:public Command{
protected:
    Light* light;
public:
    LightCommand(Light* l){
        light=l;
    }

    void execute() override{
        light->turnOn();
    }

    void undo() override{
        light->turnOff();
    }
};

class FanCommand:public Command{
protected:
    Fan* fan;
public:
    FanCommand(Fan* f){
        fan=f;
    }

    void execute() override{
        fan->turnOn();
    }

    void undo() override{
        fan->turnOff();
    }
};

class Remote{
private:
    static const int numbutton=4;  // remote has four buttons
    Command* button[numbutton];
    bool buttonPressed[numbutton];
public:
    Remote(){
        for(int i=0;i<numbutton;i++){
            button[i]=nullptr;
            buttonPressed[i]=false;
        }
    }

    void setCommand(int idx,Command* cmd){
        if(idx>=0 && idx<numbutton){
            if(button[idx]!=nullptr)
                delete button[idx];
            
            button[idx]=cmd;
            buttonPressed[idx]=false;
        }
    }

    void pressButton(int idx){
        if(idx>=0 && idx<numbutton && button[idx]!=nullptr){
            if(buttonPressed[idx]==false)
                button[idx]->execute();
            else
                button[idx]->undo();
            
            buttonPressed[idx] = !buttonPressed[idx];
        }else{
            cout<<"No command assigned at button "<<idx<<'\n';
        }
    }

    ~Remote(){
        for(int i=0;i<numbutton;i++){
            if(button[i]!=nullptr)
                delete button[i];
        }
    }

};

int main(){
    Light* l=new Light();
    Fan* f=new Fan();

    LightCommand* lc=new LightCommand(l);
    FanCommand* fc=new FanCommand(f);

    Remote* r=new Remote();
    r->setCommand(0,lc);  // button 0 set as light button
    r->setCommand(1,fc); // button 1 set as fan button

    r->pressButton(0);  // toggling the light button
    r->pressButton(0);

    r->pressButton(1); // toggling the Fan button
    r->pressButton(1);

}