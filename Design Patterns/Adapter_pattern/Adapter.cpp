#include<iostream>
#include<string>
using namespace std;

class IReports{
public:
    virtual string getJsonData(const string& s)=0;
    virtual ~IReports() {}
};

class XmlDataProvider{
public:
    string getXmlData(const string& data){
        size_t sep=data.find(':');
        string name=data.substr(0,sep);
        string id=data.substr(sep+1);

        return "<user>"
                "<name>" + name +"</name>"
                "<id>" + id +"</id>"
                "</user>";
    }
};

class Adapter:public IReports{
private:
    XmlDataProvider* xml;
public:
    Adapter(XmlDataProvider* x){
        this->xml=x;
    }
    string getJsonData(const string& data){
        string xml_data=xml->getXmlData(data);

        size_t startname = xml_data.find("<name>")+6;
        size_t endname = xml_data.find("</name>");
        string name = xml_data.substr(startname,endname-startname);

        size_t startid = xml_data.find("<id>")+4;
        size_t endid = xml_data.find("</id>");
        string id = xml_data.substr(startid,endid-startid);

        return "{\"name\":\"" + name + "\", \"id\":" + id + "}";
    }
};

class Client{
public:
    void getReport(IReports* report,string rawData){
        cout<<"Json Data: "<<report->getJsonData(rawData)<<'\n';
    }
};

int main(){
    XmlDataProvider* x=new XmlDataProvider();
    Adapter* a=new Adapter(x);

    string data="John:54";

    Client* c=new Client();
    c->getReport(a,data);

    delete x;
    delete a;
    delete c;
    return 0;
}