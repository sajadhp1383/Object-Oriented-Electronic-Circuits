#ifndef GATE_HPP  
#define GATE_HPP

#include "global.hpp"
#include "wire.hpp"

class Wire;

class gates  
{
protected:
    string name;
    Wire *i1, *i2, *i3, *i4, *o1;
    int gateDelay;
    char lastOutputValue;

public:
    gates(Wire &a, Wire &b, Wire &c, Wire &d, Wire &w, int delay) : 
        i1(&a), i2(&b), i3(&c), i4(&d), o1(&w), gateDelay(delay) {};
    gates(Wire &a, Wire &b, Wire &c, Wire &w, int delay) : 
        i1(&a), i2(&b), i3(&c), o1(&w), gateDelay(delay) {};
    gates(Wire &a, Wire &b, Wire &w, int delay) : 
        i1(&a), i2(&b), o1(&w), gateDelay(delay) {
        a.attachGate(this);
        b.attachGate(this);
        w.attachGate(this);
    };
    gates(Wire &a, Wire &w, int delay) : 
        i1(&a), o1(&w), gateDelay(delay) {};
    gates() = default;
    ~gates() = default;
    
    bool flag;
    bool getFlag() { return flag; }
    virtual void evl() {};
    char out() { return o1->value(); }
    void introduce();
    void printValues();
    void scheduleEventIfChanged(char newValue);
};


class Or : public gates {
public:
    Or(Wire &a, Wire &b, Wire &w, int delay) : gates(a, b, w, delay) { name = "OR"; }
    void evl() override;  
};

class And : public gates {
public:
    And(Wire &a, Wire &b, Wire &w, int delay) : gates(a, b, w, delay) { name = "AND"; }
    void evl() override;
};

class Not : public gates {
public:
    Not(Wire &a, Wire &w, int delay) : gates(a, w, delay) { name = "NOT"; }
    void evl() override;
};

class Nand : public gates {
public:
    Nand(Wire &a, Wire &b, Wire &w, int delay) : gates(a, b, w, delay) { name = "NAND"; }
    void evl() override;
};

class Nor : public gates {
public:
    Nor(Wire &a, Wire &b, Wire &w, int delay) : gates(a, b, w, delay) { name = "NOR"; }
    void evl() override;
};

class Xor : public gates {
public:
    Xor(Wire &a, Wire &b, Wire &w, int delay) : gates(a, b, w, delay) { name = "XOR"; }
    void evl() override;
};

class And_3 : public gates {
public:
    And_3(Wire &a, Wire &b, Wire &c, Wire &w, int delay) : gates(a, b, c, w, delay) {}
    void evl() override;
};

class Or_3 : public gates {
public:
    Or_3(Wire &a, Wire &b, Wire &c, Wire &w, int delay) : gates(a, b, c, w, delay) {}
    void evl() override;
};

class Or_4 : public gates {
public:
    Or_4(Wire &a, Wire &b, Wire &c, Wire &d, Wire &w, int delay) : gates(a, b, c, d, w, delay) {}
    void evl() override;
};

#endif 