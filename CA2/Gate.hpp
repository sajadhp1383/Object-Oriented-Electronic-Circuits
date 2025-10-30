#include"Wire.hpp"

class gates {
protected:
    wire *i1, *i2, *o1;
    int gateDelay, lastEvent;
    char lastValue;
    void timingActivity2();
    void timingActivity1();
    static int numberOfGates;
public:
    int gateIdentifier;
    gates(wire& a, wire& w, int d);
    gates(wire& a, wire& b, wire& w, int d);
    gates(){}
    virtual ~gates() = default;
    char getOutputValue() const {return o1->value;}
    char getOutputventTime() const {return o1->eventTime;}
    virtual void evl() = 0;
};
