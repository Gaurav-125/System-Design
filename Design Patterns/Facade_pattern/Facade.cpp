#include<iostream>
using namespace std;

class PowerSupply{
public:
    void powerOn(){
        cout<<"Power Supply: power on.....\n";
    }
};

class CoolingSystem{
public:
    void cool(){
        cout<<"Cooling System: cooling on......\n";
    }
};

class CPU{
public:
    void initialize(){
        cout<<"CPU: Initialization start......\n";
    }
};

class Memory{
public:
    void selfTest(){
        cout<<"Memory: self test passed........\n";
    }
};

class HardDrive{
public:
    void spin(){
        cout<<"Hard Drive: Spinning up........\n";
    }
};

class BIOS{
public:
    void boot(CPU &cpu,Memory &mem){
        cout<<"BIOS: booting CPU and Memory Checks.....\n";
        cpu.initialize();
        mem.selfTest();
    }
};

class OperatingSystem{
public:
    void load(){
        cout<<"Operating System: Loading into memory......\n";
    }
};

class Facade{
private:
    PowerSupply p;
    CoolingSystem c;
    CPU cpu;
    Memory m;
    HardDrive h;
    BIOS bios;
    OperatingSystem os;
public:
    void startComputer(){
        cout<<"Starting computer.......\n";
        p.powerOn();
        c.cool();
        bios.boot(cpu,m);
        h.spin();
        os.load();
        cout<<"Computer Booted Successfully\n";
    }
};

int main(){
    Facade f;
    f.startComputer();

}