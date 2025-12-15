#include <cstdio>
//#include <iostream>
//#include <math.h>
#include <pico/stdlib.h>

class Planet{
    protected:
        static Planet *inst;
        Planet(){}
        ~Planet(){}
    public:
        static Planet *GetInstance();
};

Planet *Planet::inst = 0;

Planet *Planet::GetInstance(){
    if(inst ==0){
        inst = new Planet();
    }
    return inst;
}

class Only:protected Planet {
public:
    void MyToyota(){
        printf("just me and my toyota\n");
    }        
};

int main(){
    stdio_init_all();
    Planet *MyPlanet = Planet::GetInstance();
    printf( "MyPlanet address: %x\n",MyPlanet);

    Planet *MyPlanet2 = Planet::GetInstance();
    printf( "MyPlanet2 address: %x\n",MyPlanet2);

    Only myOnly;
    myOnly.MyToyota();

    return 0;
}