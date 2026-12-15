#include<iostream>
#include<string>
#include<vector>
#include<stdexcept>

using namespace std;

// basice interface for files and folders
class FileSystemItem{
public:
    virtual void ls(int indent=0) = 0;
    virtual void openAll(int indent=0)=0;
    virtual int getSize()=0;
    virtual FileSystemItem* cd(const string& name)=0;
    virtual string getName()=0;
    virtual bool isFolder()=0;
};

class File:public FileSystemItem{
    string name;
    int size;
public:
    File(const string& name,int size){
        this->name=name;
        this->size=size;
    }

    void ls(int indent=0) override{
        cout<<string(indent,' ')<<name<<'\n';
    }

    void openAll(int indent=0) override{
        cout<<string(indent,' ')<<name<<'\n';
    }

    int getSize() override{
        return this->size;
    }

    FileSystemItem* cd(const string& name) override{
        return nullptr;
    }

    string getName() override{
        return this->name;
    }

    bool isFolder() override{
        return 0;
    }
};

class Folder:public FileSystemItem{
    string name;
    vector<FileSystemItem*> children;
public:
    Folder(const string& name){
        this->name=name;
    }

    ~Folder(){
        for(auto c:children) delete c;
    }

    void add(FileSystemItem* item){
        children.push_back(item);
    }

    void ls(int indent=0) override{
        for(auto child:children){
            if(child->isFolder()){
                cout<<string(indent,' ')<<"+ "<<child->getName()<<'\n';  // + indicates folder
            }else{
                cout<<string(indent,' ')<<child->getName()<<'\n'; 
            }
        }
    }

    void openAll(int indent=0) override{
        cout<<string(indent,' ')<<"+ "<<name<<'\n';
        for(auto child:children){
            child->openAll(indent + 4);
        }
    }

    int getSize() override{
        int total=0;
        for(auto child:children){
            total+=child->getSize();
        }
        return total;
    }

    FileSystemItem* cd(const string& target) override{
        for(auto child:children){
            if(child->isFolder() && child->getName()==target){
                return child;
            }
        }
        return nullptr;
    }

    string getName() override{
        return this->name;
    }

    bool isFolder() override{
        return true;
    }
};

int main(){
    Folder* root=new Folder("root");
    root->add(new File("file1.txt",1));
    root->add(new File("file2.txt",1));

    Folder* docs=new Folder("docs");
    docs->add(new File("docs1.doc",1));
    docs->add(new File("docs2.doc",1));
    root->add(docs);

    Folder* images=new Folder("images");
    images->add(new File("image1.img",1));
    images->add(new File("image2.img",1));
    root->add(images);

    root->ls();
    docs->ls();

    root->openAll();

    FileSystemItem *cwd=root->cd("docs");
    if(cwd!=nullptr){
        cwd->ls();
    }else{
        cout<<"\n Could not cd into docs \n";
    }

    cout<<root->getSize();

    delete root;
    return 0;
}