#include<iostream>
#include<string>

using namespace std;

// Base class defining template
class ModelTrainer{
public:
    void trainPipeLine(const string& path){
        load(path);
        preProcess();
        train();
        evaluate();
        save();
    }
protected:
    void load(const string& path){
        cout<<"data is loading.....\n";
    }

    virtual void preProcess(){
        cout<<"splitting data into training and test set......\n";
    }

    virtual void train() = 0;

    virtual void evaluate() = 0;

    virtual void save(){
        cout<<"model save in disk at default location.......\n";
    }
};

// Concrete subclass 1
class NeuralNetwork: public ModelTrainer{
public:
    void train() override{
        cout<<"Neural Network Model getting trained........\n";
    }

    void evaluate() override{
        cout<<"Evaluating the Neural Network Model........\n";
    }

    void save() override{
        cout<<"Model save at secified location.......\n";
    }
};

// Concrete subclass 2
class ConvolutionModel: public ModelTrainer{
public:
    void train() override{
        cout<<"Convolution Model is getting trained.......\n";
    }
    
    void evaluate() override{
        cout<<"Convolution Model is getting evaluated........\n";
    }
};

int main(){
    cout<<"training Neural Network:\n";
    ModelTrainer* m1=new NeuralNetwork();
    m1->trainPipeLine("file1");

    cout<<"\nTraining Convolution Model......\n";
    ModelTrainer* m2=new ConvolutionModel();
    m2->trainPipeLine("file2");
}