#include "Circuit.hpp"

int main() {
    wire A, B, Cin, Sum, Carry;

    
    A.put('1', 0);    
    B.put('1', 0);    
    Cin.put('0', 0);  

    cout<<"here is input: "<<endl<<"A: "<<A.value<<endl<<"B: "<<B.value<<endl<<"Cin: "<<Cin.value<<endl;
    cout<<"here is event time: "<<endl<<"A: "<<A.eventTime<<endl<<"B: "<<B.eventTime<<endl<<"Cin: "<<Cin.eventTime<<endl;
    
    wire w1, w2, w3, w4, w5;  
    gates* xor1 = new xorGate(A, B, w2, 1);   
    gates* xor2 = new xorGate(w2, Cin, Sum, 1); 
    gates* and1 = new andGate(A, B, w1, 1);   
    gates* and2 = new andGate(w2, Cin, w3, 1); 
    gates* or1  = new orGate(w1, w3, Carry, 1);   

    
    Circuit circuit;
    circuit.addGate(xor1);
    circuit.addGate(xor2);
    circuit.addGate(and1);
    circuit.addGate(and2);
    circuit.addGate(or1);

    
    circuit.evl();

    
    cout<<"here is output: "<<endl<<"Sum: "<<Sum.value<<endl<<"Carry: "<<Carry.value<<endl;
    cout<<"here is event time: "<<endl<<"Sum: "<<Sum.eventTime<<endl<<"Carry: "<<Carry.eventTime<<endl;    

        
    delete xor1;
    delete xor2;
    delete and1;
    delete and2;
    delete or1;

    return 0;
}



