#include "GateLogic.hpp"

class Circuit{
public:
    vector<gates*> gatelist;
    void addGate(gates* g);
    void evl();
};


