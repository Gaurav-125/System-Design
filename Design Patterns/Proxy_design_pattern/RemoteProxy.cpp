#include<iostream>
#include<string>

using namespace std;

class IDataService{
public:
    virtual string fetchData() = 0;
    virtual ~IDataService() {}
};



int main(){

}