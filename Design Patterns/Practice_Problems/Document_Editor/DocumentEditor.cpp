#include<iostream>
#include<string>
#include<vector>

using namespace std;

class DocumentElement{
public:
    virtual string render()=0;
};

class TextElement: public DocumentElement{
private:
    string text;
public:
    TextElement(string text){
        this->text=text;
    }

    string render() override{
        return this->text;
    }
};

class ImageElement: public DocumentElement{
private:
    string imagePath;
public:
    ImageElement(string imagePath){
        this->imagePath=imagePath;
    }

    string render() override{
        return this->imagePath;
    }
};

class NewLineElement: public DocumentElement{
public:
    string render() override{
        return "\n";
    }
};

class TabSpaceElement: public DocumentElement{
public:
    string render() override{
        return "\t";
    }
};

class Document{
private:
    vector<DocumentElement*> element;
public:
    void addElement(DocumentElement* elem){
        element.push_back(elem);
    }

    string render(){
        string result="";
        for(auto ele:element){
            result+=ele->render();
        }
        return result;
    }
};

class Persistance{
public:
    virtual void save(const string& path)=0;
};

class FileStorage: public Persistance{
public:
    void save(const string& data){
        // code to save on file storage
        cout<<"\nSaved on FileStorage.\n";
        cout<<data<<'\n';
    }
};

class DBstorage: public Persistance{
public:
    void save(const string& data){
        // code to save on DB
        cout<<"\nSave on database.\n";
        cout<<data<<'\n';
    }
};

class DocumentEditor{
private:
    Document* document;
    Persistance* storage;
    string renderDoc;

public:
    DocumentEditor(Document* document, Persistance* storage){
        this->document=document;
        this->storage=storage;
    }

    void addText(string text){
        document->addElement(new TextElement(text));
    }

    void addImage(string image){
        document->addElement(new ImageElement(image));
    }

    void addNewLine(){
        document->addElement(new NewLineElement());
    }

    void addTabSpace(){
        document->addElement(new TabSpaceElement());
    }

    string render(){
        if(renderDoc.empty()){
            renderDoc=document->render();
        }
        return renderDoc;
    }

    void SaveDocument(){
        storage->save(render());
    }
};



int main(){
    Document* document=new Document();
    Persistance* persistance=new FileStorage();

    DocumentEditor* editor=new DocumentEditor(document,persistance);

    editor->addText("Hello World");
    editor->addNewLine();
    editor->addText("I am Computer Science Student.");
    editor->addTabSpace();
    editor->addText("In KIIT University");
    editor->addNewLine();
    editor->addImage("KiitLogo.png");

    string file=editor->render();
    cout<<file<<'\n';

    editor->SaveDocument();
}