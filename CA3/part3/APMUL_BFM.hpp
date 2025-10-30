#include "systemc.h"
#include <iostream>

#define APMULSIZE 16
#define MUL_CYCLE 8
#define REG_IN_CYCLE 1
#define REG_OUT_CYCLE 1
#define MUL_SIGNAL 2

SC_MODULE(APMULBFM){
    sc_in_clk clk;
    sc_in<bool> rst;

    sc_port<sc_signal_in_if <sc_logic > >  startA;
    sc_port<sc_signal_out_if<sc_logic > >  readyA;
    sc_port<sc_signal_in_if <sc_lv<APMULSIZE> > > opndA, opndB;
    sc_port<sc_signal_out_if<sc_lv<APMULSIZE> > > multW;

    SC_CTOR(APMULBFM){
        SC_CTHREAD(evaluate, clk.pos());
        reset_signal_is(rst, true);
    }

    void evaluate(){
            while(true){

                if (rst.read() == true){
                    multW->write(0);
                    readyA->write(sc_logic_1);
                }
                else if (startA->read() ==  sc_logic_1){
                    while (startA->read() == sc_logic_1){ 
                    readyA->write(sc_logic_0);
                    wait();
                    }
                int counterA = 0;
                int counterB = 0;
                for (int i = APMULSIZE-1 ; i >= APMULSIZE/2  ; i--){
                    if ((opndA->read()[i] == sc_logic_0))
                        counterA++;
                    else
                        break;
                }
                for (int i = APMULSIZE-1 ; i >= APMULSIZE/2  ; i--){
                    if ((opndB->read()[i] == sc_logic_0))
                        counterB++;
                    else
                        break;
                }
                int wait_cycle = counterA + counterB + MUL_CYCLE + REG_IN_CYCLE + REG_OUT_CYCLE + MUL_SIGNAL;
                while (wait_cycle > 0) {
                    wait_cycle --; 
                    wait();
                }
                sc_lv<APMULSIZE*2>  full_answer = sc_lv<APMULSIZE*2>(opndA->read().to_uint() * opndB->read().to_uint());
                
                cout << "\nfull    result is  = " <<full_answer<<endl;
                cout << "deliverd result is  = " <<full_answer.range(APMULSIZE*2-1 , APMULSIZE)<<endl;

                multW->write(full_answer.range(APMULSIZE*2-1 , APMULSIZE) );
                readyA->write(sc_logic_1);
                }   
                
            wait();
            }
    }
};
