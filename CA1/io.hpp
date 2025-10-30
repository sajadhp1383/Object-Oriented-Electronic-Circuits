#ifndef IO_HPP  
#define IO_HPP

#include "global.hpp"
#include "gate.hpp"
#include "circuit.hpp"

class Interface {
public:
    Interface() = default;  
    ~Interface() = default; 
    
    void run();
    void showOutput();

private:
    Circuit circuit;
    vector<gates*> input_gates;  
    void readVerilogNetlist();
    void readTestBench();
};

#endif 