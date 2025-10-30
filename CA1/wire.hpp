#ifndef WIRE_HPP  
#define WIRE_HPP

#include "global.hpp"


class gates;

class Wire {
private:
    char val = 'X';  
    string name;
    bool stage = false;
    vector<gates*> connectedGates;

public:
    
    explicit Wire(const string& assign_name = "") : name(assign_name) {}
    
    
    char value() const { return val; }
    void setValue(char v) { val = v; }
    string getName() const { return name; }
    
    
    void attachGate(gates* g) {
        connectedGates.push_back(g);
    }
    
    const vector<gates*>& getConnectedGates() const {
        return connectedGates;
    }
};

#endif 