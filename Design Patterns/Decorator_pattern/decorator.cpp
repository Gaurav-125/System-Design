#include<iostream>
using namespace std;

class Character{
public:
    virtual string getAbilities() const = 0;
    virtual ~Character() {}
};

// Concrete Component
class SuperHero:public Character{
public:
    string getAbilities() const override{
        return "SuperHero ";
    }
};

// Decorator
class CharacterDecorator:public Character{
protected:
    Character* character;
public:
    CharacterDecorator(Character* c){
        this->character=c;
    }
};

class Gun:public CharacterDecorator{
public:
    Gun(Character* c):CharacterDecorator(c) { }
    
    string getAbilities() const override{
        return character->getAbilities()+"with gun ";
    }
};

class Fly:public CharacterDecorator{
public:
    Fly(Character* c): CharacterDecorator(c) { }

    string getAbilities() const override{
        return character->getAbilities() + "with Flying power ";
    }
};

class HighSpeed:public CharacterDecorator{
public:
    HighSpeed(Character* c): CharacterDecorator(c) { }

    string getAbilities() const override{
        return character->getAbilities()+"with High speed ";
    }
};

int main(){
    Character* s=new SuperHero();
    cout<<"Base character: "<<s->getAbilities()<<'\n';
    s=new Gun(s);
    cout<<"After Gun: "<<s->getAbilities()<<'\n';
    s=new Fly(s);
    cout<<"After Flying power: "<<s->getAbilities()<<'\n';
    s=new HighSpeed(s);
    cout<<"After HighSpeed: "<<s->getAbilities()<<'\n';

    delete s;
}