#include "systemc.h"
#define MULSIZE 8
SC_MODULE(MUL){
    sc_in_clk clk;
    sc_in<bool> rst;

    sc_port<sc_signal_in_if <sc_logic > >  startB;
    sc_port<sc_signal_out_if<sc_logic > >  readyB;
    sc_port<sc_signal_in_if <sc_lv<MULSIZE> > > Multiplicand, Multiplier;
    sc_port<sc_signal_out_if<sc_lv<MULSIZE*2> > > Product;

    sc_lv<MULSIZE*2> temp_product;

    SC_CTOR(MUL){
        SC_CTHREAD(evaluate, clk.pos());
        reset_signal_is(rst, true);
    }
    void evaluate(){
        while (true){
            if (rst.read() == true){
                temp_product = 0;
                Product->write(0);
                readyB->write(sc_logic_1);
            }
            else if (startB->read() ==  sc_logic_1){
                while (startB->read() == sc_logic_1) 
                {
                readyB->write(sc_logic_0);
                wait();
                }
                
                sc_lv<MULSIZE> mcand = Multiplicand->read();
                sc_lv<MULSIZE> mult = Multiplier->read();

                temp_product = 0;
                for (int i = 0; i < MULSIZE; i++){
                    if (mult[i] == sc_logic_1) {
                        temp_product = (temp_product.to_uint() + (mcand.to_uint() << i));
                    }
                    wait();
                }
                Product->write(temp_product);
                readyB->write(sc_logic_1);
            }
            wait();
        }
    }
};

