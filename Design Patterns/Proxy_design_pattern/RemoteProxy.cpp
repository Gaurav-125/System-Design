#include<iostream>
#include<string>

using namespace std;

class IDataService{
public:
    virtual string fetchData() = 0;
    virtual ~IDataService() {}
};

class RealDataService: public IDataService{
public:
    RealDataService(){
        cout<<"Real DataService Connecting........\n";
    }

    string fetchData() override{
        return "Fetching data from Real Data Service.......";
    }
};

class ProxyDataService: public IDataService{
private:
    RealDataService* realservice;
public:
    ProxyDataService(){
        cout<<"Proxy Server........\n";
        realservice=new RealDataService();
    }

    string fetchData() override{
        cout<<"Fetching data from Real Server.......\n";
        return realservice->fetchData();
    }
};

int main(){
    ProxyDataService* p=new ProxyDataService();
    string data=p->fetchData();
    cout<<data<<'\n';
}