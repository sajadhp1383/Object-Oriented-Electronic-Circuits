#include"Circuit.hpp"

void Circuit::addGate(gates* g){
    gatelist.push_back(g);
}

void Circuit::evl(){
    bool changed;
    do{
        changed=false;
        for (auto& gate : gatelist){
            char oldValue = gate->getOutputValue();
            gate->evl();
            if(gate->getOutputValue() != oldValue){
                changed=true;
            }
        }
    }while(changed);
}