#include "systemc.h"
#include "MUL.hpp"
#include <iostream>

#define APMULSIZE 16

SC_MODULE(APMUL){
    sc_in_clk clk;
    sc_in<bool> rst;

    sc_port<sc_signal_in_if <sc_logic > >  startA;
    sc_port<sc_signal_out_if<sc_logic > >  readyA;
    sc_port<sc_signal_in_if <sc_lv<APMULSIZE> > > opndA, opndB;
    sc_port<sc_signal_out_if<sc_lv<APMULSIZE> > > multW;


    MUL *Multiplier;
    sc_signal<sc_logic> startB;
    sc_signal<sc_logic> readyB;

    sc_signal<sc_lv<APMULSIZE/2> > mul_opndA, mul_opndB;
    sc_signal<sc_lv<APMULSIZE> > product;

    sc_signal<sc_lv<APMULSIZE> > regA;
    sc_signal<sc_lv<APMULSIZE> > regB;
    sc_signal<sc_lv<APMULSIZE> > regO;

    SC_CTOR(APMUL): Multiplier(new MUL("Multiplier")){
        Multiplier->clk(clk);
        Multiplier->rst(rst);
        Multiplier->startB(startB);
        Multiplier->readyB(readyB);
        Multiplier->Multiplicand(mul_opndA);
        Multiplier->Multiplier(mul_opndB);
        Multiplier->Product(product);

        SC_CTHREAD(evaluate, clk.pos());
        reset_signal_is(rst, true);
    }

    void evaluate(){

        while (true){
            if (rst.read() == true){
                multW->write(0);
                readyA->write(sc_logic_1);
                startB.write(sc_logic_0);
            }
            else if (startA->read() ==  sc_logic_1){
                while (startA->read() == sc_logic_1){ 
                readyA->write(sc_logic_0);
                wait();
                }

                regA.write(opndA->read());
                regB.write(opndB->read());
                wait();

                int counterA = 0;
                int counterB = 0;
                bool A_found = false;
                bool B_found = false;
                for (int i = 0 ; i<APMULSIZE/2 ; i++){
                    if ((regA.read()[APMULSIZE-1] == sc_logic_0) && !A_found){
                        counterA++;
                        regA.write(regA.read() << 1);
                    }
                    else{
                        A_found = true;
                    }
                    if ((regB.read()[APMULSIZE-1] == sc_logic_0) && !B_found){
                        counterB++;
                        regB.write(regB.read() << 1);
                    }
                    else{
                        B_found = true;
                    }
                    wait();
                    if (A_found && B_found)
                        break;
                }

                mul_opndA.write(regA.read().range(APMULSIZE-1,APMULSIZE/2));
                mul_opndB.write(regB.read().range(APMULSIZE-1,APMULSIZE/2));
                
                startB.write(sc_logic_1);
                wait();
                startB.write(sc_logic_0);
                wait();

                while (readyB.read() == sc_logic_0){
                    wait();
                }

                
                regO.write(product.read());
                wait();
                multW->write(regO.read() >> (counterA + counterB));
                readyA->write(sc_logic_1);

                cout << "un approximate =" << (sc_lv<16>((opndA->read().range(APMULSIZE-1, APMULSIZE/2).to_uint()) * 
                (opndB->read().range(APMULSIZE-1, APMULSIZE/2).to_uint()) )   ,sc_lv<16>(0)) << endl;  

                cout << "approximate    =" << (regO.read() >> (counterA + counterB),sc_lv<16>(0)) <<  endl;
                cout << "deliverd       =" << (regO.read() >> (counterA + counterB)) <<  endl;
                cout << "real ans       =" << sc_lv<32>(opndA->read().to_uint() * opndB->read().to_uint()) << endl;

            }
            wait();
        }
    }
};

