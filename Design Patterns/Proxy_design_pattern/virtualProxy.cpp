#include<iostream>
#include<string>

using namespace std;

class IImage{
public:
    virtual void display()=0;
    virtual ~IImage() {}
};

class RealImage:public IImage{
private:
    string image;
public:
    RealImage(string& image){
        this->image=image;
    }

    void display() override{
        cout<<this->image<<'\n';
    }
};

class ProxyImage:public IImage{
private:
    string image;
public:
    ProxyImage(string& image){
        this->image=image;
    }

    void display() override{
        RealImage* r = new RealImage(image);
        r->display();
    }
};

int main(){
    string image1="image1.png";
    string image2="image2.png";

    ProxyImage* p1=new ProxyImage(image1);
    p1->display();

    ProxyImage* p2=new ProxyImage(image2);
    p2->display();
}