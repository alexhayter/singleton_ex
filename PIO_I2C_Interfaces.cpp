#include <cstdio>
//#include <string>
//#include <iostream>
#include <math.h>
#include <pico/stdlib.h>
#include "hardware/pio.h"
#include "pio_i2c.h"

class Interfaces{
    protected:
        //Interfaces(const std::string value): value_(value){}
        Interfaces(uint value): value_(value){
            printf("max num_interfaces = 8\n");
        }
 
        ~Interfaces(){}

        static Interfaces* Interfaces_;
        
        //std::string value_;
        uint value_;


    public:
        Interfaces(Interfaces &other) = delete;
        void operator=(const Interfaces &) = delete;

        //static Interfaces *GetInstance(const std::string& value);
        static Interfaces *GetInstance(uint value);

        //void SomeBusinessLogic(uint value()){}

        //std::string value() const{
        //    return value_;
        //}
       uint value() {
        if (value_ > 8){
            return 8;
        }
        else
        {
        return value_;}
       }
};


Interfaces *Interfaces::Interfaces_ = nullptr ;

Interfaces *Interfaces::GetInstance(uint value){
    if(Interfaces_ ==nullptr){
        Interfaces_ = new Interfaces(value);
    }

    return Interfaces_;
}

void Foo(){
    Interfaces* Interfaces = Interfaces::GetInstance(6);
    //std::cout << Interfaces->value() << '\n';
    printf("1. %i \n",Interfaces->value());
}

void Bar(){
    Interfaces* Interfaces = Interfaces::GetInstance(2);
    //std::cout << Interfaces->value() << '\n';
        printf("2. %i \n",Interfaces->value());
}



int main(){
    stdio_init_all();
    Foo();
    Bar();
   

    return 0;
}