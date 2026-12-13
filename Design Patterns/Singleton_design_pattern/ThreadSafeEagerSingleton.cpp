#include<iostream>
using namespace std;

class Singleton{
private:
    static Singleton* instance;

    Singleton(){

    }
public:
    static Singleton* getInstance(){
        return instance;
    }
};

// initialize static member
Singleton* Singleton::instance=new Singleton();  // but this is not good practice, it will consume memory even if we don't need Singleton class

int main(){
    Singleton* s1=Singleton::getInstance();
    Singleton* s2=Singleton::getInstance();

    cout<<(s1==s2);
}