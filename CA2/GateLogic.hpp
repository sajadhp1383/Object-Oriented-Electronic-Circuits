#include "Gate.hpp"


class andGate: public gates {
public:
    andGate(wire& a, wire& b, wire& w, int d) : gates(a, b, w, d) {}
    ~andGate(){};
    void evl();
};

class orGate: public gates {
public:
    orGate(wire& a, wire& b, wire& w, int d) : gates(a, b, w, d) {}
    ~orGate(){};
    void evl();
};

class notGate: public gates {
public:
    notGate(wire& a, wire& w, int d) : gates(a, w, d) {}
    ~notGate(){};
    void evl();
};

class xorGate: public gates {
public:
    xorGate(wire& a, wire& b, wire& w, int d) : gates(a, b, w, d) {}
    ~xorGate(){};
    void evl();
};

