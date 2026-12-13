#include<iostream>
#include<vector>
#include<string>
#include<Algorithm>
using namespace std;

class ISubscriber{
public:
    virtual void update()=0;
    virtual ~ISubscriber() {}
};

class IChannel{
public:
    virtual void Subscribe(ISubscriber* subs)=0;
    virtual void UnSubscribe(ISubscriber* subs)=0;
    virtual void notifySubscriber()=0;
    virtual ~IChannel() {}
};

class Channel:public IChannel{
private:
    string name;
    vector<ISubscriber*> subscribers;
    string latestvideo;
public:
    Channel(const string& name){
        this->name=name;
    }

    void Subscribe(ISubscriber* subscriber) override{
        if(find(subscribers.begin(),subscribers.end(),subscriber)==subscribers.end()){
            subscribers.push_back(subscriber);
        }
    }

    void UnSubscribe(ISubscriber* subscriber) override{
        auto it=find(subscribers.begin(),subscribers.end(),subscriber);
        if(it!=subscribers.end()){
            subscribers.erase(it);
        }
    }

    void notifySubscriber() override{
        for(ISubscriber* sub:subscribers){
            sub->update();
        }
    }

    void uploadVideo(const string& latestVideo){
        this->latestvideo=latestVideo;
        cout<<latestVideo<<" uploaded\n";
        notifySubscriber();
    }

    string getVideoData(){
        return this->latestvideo;
    }
};

class Subscriber:public ISubscriber{
private:
    string name;
    Channel* channel;
public:
    Subscriber(const string& name,Channel* channel){
        this->name=name;
        this->channel=channel;
    }

    void update() override{
        cout<<"Hello! "<<this->name<<" check "<<" new video "<<this->channel->getVideoData()<<'\n';
    }
};

int main(){
    // a channel created
    Channel* c=new Channel("Coding");

    // Subscribers created
    ISubscriber* s1=new Subscriber("Vivek",c);
    ISubscriber* s2=new Subscriber("Vikash",c);

    // Vivek and Vivek subscribed the channel Coding
    c->Subscribe(s1);
    c->Subscribe(s2);

    // channel Coding uploaded a new video
    c->uploadVideo("Observer Pattern Tutorials");

    // vikash unsubscribed tha channel coding
    c->UnSubscribe(s2);

    c->uploadVideo("Design Pattern"); // now only vivek will get notification
}