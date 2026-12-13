#include <iostream>
#include <mutex>  // my c++ version is older so mutex is not working 
using namespace std;

class Singleton{
private:
    static Singleton* instance;
    static mutex mtx;
    Singleton(){

    }
public:
    static Singleton* getInstance(){
        if(instance==nullptr){   // first check no locking
            lock_guard<mutex> lock(mtx); // lock only if needed
            if(instance==nullptr){   // second check after acquiring lock
                instance=new Singleton();
            }
        }
        return instance;
    }
};

// initialize static member
Singleton* Singleton::instance=nullptr;
mutex Singleton::mtx;

int main(){
    Singleton *s1=Singleton::getInstance();
    Singleton *s2=Singleton::getInstance();

    cout<<(s1==s2);
}