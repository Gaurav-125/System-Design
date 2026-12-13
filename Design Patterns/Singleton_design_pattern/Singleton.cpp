#include<bits/stdc++.h>
using namespace std;

class Singleton{
private:
    static Singleton* instance;  
    // inline static Singleton* instance=nullptr;  // my c++ version is older than c++17, hence can't use this
    Singleton(){

    }
public:
    static Singleton* getInstance(){
        if(instance==nullptr){
            instance=new Singleton();
        }
        return instance;
    }
};

// initialize static member
Singleton* Singleton::instance=nullptr;  // before c++ 17 we can only declare static member inside the class can't define.

int main(){
    Singleton* s1=Singleton::getInstance();
    Singleton* s2=Singleton::getInstance();
    cout<<(s1==s2);
}