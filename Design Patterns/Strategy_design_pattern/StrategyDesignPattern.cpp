#include <iostream>
using namespace std;

// strategy interface for walk
class Walkable{
public:
    virtual void walk()=0;
    virtual ~Walkable() {}
};

class NormalWalk:public Walkable{
public:
    void walk() override{
        cout<<"Normal Walk\n";
    }
};

class NoWalk:public Walkable{
public:
    void walk() override{
        cout<<"No Walk\n";
    }
};

// strategy interface for talk
class Talkable{
public:
    virtual void talk()=0;
    virtual ~Talkable() {}
};

class NormalTalk:public Talkable{
public:
    void talk(){
        cout<<"Normal Talk\n";
    }
};

class NoTalk:public Talkable{
public:
    void talk(){
        cout<<"No Talk\n";
    }
};


// strategy interface for fly
class Flyable{
public:
    virtual void fly()=0;
    virtual ~Flyable() {}
};

class NormalFly:public Flyable{
public:
    void fly(){
        cout<<"Normal Fly\n";
    }
};

class NoFly:public Flyable{
public:
    void fly(){
        cout<<"No fly\n";
    }
};

// Robot Base class
class Robot{
protected:
    Walkable* walkrobo;
    Talkable* talkrobo;
    Flyable* flyrobo;
public:
    Robot(Walkable* w,Talkable *t,Flyable* f){
        this->walkrobo=w;
        this->talkrobo=t;
        this->flyrobo=f;
    }

    void walk(){
        walkrobo->walk();
    }

    void talk(){
        talkrobo->talk();
    }

    void fly(){
        flyrobo->fly();
    }

    virtual void projection()=0;
};



// Different types of Robot

class HelperRobot:public Robot{
public:
    HelperRobot(Walkable* w,Talkable* t,Flyable* f):Robot(w,t,f){
        //
    }

    void projection() override{
        cout<<"Projection of Helper robot.....\n";
    }
};

class WorkerRobot:public Robot{
public:
    WorkerRobot(Walkable* w,Talkable* t,Flyable* f):
    Robot(w,t,f) {}

    void projection() override{
        cout<<"Projection of Worker Robot.....\n";
    }
};

int main(){
    cout<<"Helper Robot:\n";
    Robot* r1=new HelperRobot(new NormalWalk(),new NoTalk(),new NormalFly());
    r1->walk();
    r1->talk();
    r1->fly();
    r1->projection();

    cout<<"\nWorker Robot:\n";
    Robot* r2=new WorkerRobot(new NoWalk(),new NormalTalk(),new NormalFly());
    r2->walk();
    r2->talk();
    r2->fly();
    r2->projection();
}