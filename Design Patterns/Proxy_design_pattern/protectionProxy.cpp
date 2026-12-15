#include <iostream>
#include<string>

using namespace std;

class IDocumentReader{
public:
    virtual void unlockPDF(string filePath,string password) = 0;
    virtual ~IDocumentReader() {}
};

class RealDocumentReader: public IDocumentReader{
public:
    void unlockPDF(string filePath,string password) override{
        cout<<"Pdf unlock on path: "<<filePath<<"\n";
        cout<<"pdf unlocked using password: "<<password<<'\n';
        cout<<"Displaying pdf......\n";
    }
};

class User{
public:
    string name;
    bool isPremium;

    User(const string& name, bool isPremium){
        this->name=name;
        this->isPremium=isPremium;
    }
};

class ProxyDocumentReader: public IDocumentReader{
private:
    User* user;
    RealDocumentReader* realreader;
public:
    ProxyDocumentReader(User* user){
        realreader=new RealDocumentReader();
        this->user=user;
    }

    void unlockPDF(string filePath,string password) override{
        if(!user->isPremium){
            cout<<user->name<<" is Not Premium User.....\n";
            return;
        }

        realreader->unlockPDF(filePath,password);
    }
};

int main(){
    User* u1=new User("Ramesh",true);
    User* u2=new User("Vikash",false);

    ProxyDocumentReader* p1=new ProxyDocumentReader(u1);
    p1->unlockPDF("file1.pdf","12345");

    ProxyDocumentReader* p2=new ProxyDocumentReader(u2);
    p2->unlockPDF("file2.pdf","3254q2w");
}