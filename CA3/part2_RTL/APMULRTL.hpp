#include "systemc.h"
#include "MUL.hpp"
#include <iostream>

#define APMULSIZE 16

SC_MODULE(APMUL) {
    SC_HAS_PROCESS(APMUL);

    sc_in_clk clk;
    sc_in<bool> rst;

    sc_port<sc_signal_in_if<sc_logic>> startA;
    sc_port<sc_signal_out_if<sc_logic>> readyA;

    sc_port<sc_signal_in_if<sc_lv<APMULSIZE>>> opndA, opndB;

    sc_port<sc_signal_out_if<sc_lv<APMULSIZE>>> multW;

    sc_signal<sc_logic> startB;
    sc_signal<sc_logic> readyB;

    sc_signal<sc_lv<APMULSIZE/2>> mul_opndA, mul_opndB;
    sc_signal<sc_lv<APMULSIZE>> product;

    sc_signal<sc_lv<APMULSIZE>> regA, regB, regO;

    enum States {
        ST_RESET,
        IDLE,
        WAIT_FOR_LOW,
        LOAD,
        SHIFT,
        MULT_START,
        MULT_WAIT_ASSERT,
        MULT_WAIT,
        SHIFT_OUTPUT,
        OUTPUT
    };

    MUL* Multiplier;

    States state;

    int counterA, counterB;
    bool A_found, B_found;
    int shift_iter;

    APMUL(sc_module_name name) : sc_module(name) {
        Multiplier = new MUL("Multiplier");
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

    void evaluate() {
        regA = 0;
        regB = 0;
        regO = 0;
        counterA = 0;
        counterB = 0;
        A_found = false;
        B_found = false;
        shift_iter = 0;
        state = IDLE;

        wait();

        while (true) {
            switch (state) {
                case ST_RESET:
                    multW->write(0);
                    readyA->write(SC_LOGIC_1);
                    startB.write(SC_LOGIC_0);
                    state = IDLE;
                    break;

                case IDLE:
                    readyA->write(SC_LOGIC_1);
                    if (rst.read() == SC_LOGIC_1) {
                        state = ST_RESET;
                    } else if (startA->read() == SC_LOGIC_1) {
                        readyA->write(SC_LOGIC_0);
                        state = WAIT_FOR_LOW;
                    }
                    break;

                case WAIT_FOR_LOW:
                    if (rst.read() == SC_LOGIC_1) {
                        state = ST_RESET;
                    } else if (startA->read() == SC_LOGIC_0) {
                        state = LOAD;
                    }
                    break;

                case LOAD:
                    regA = opndA->read();
                    regB = opndB->read();
                    counterA = 0;
                    counterB = 0;
                    A_found = false;
                    B_found = false;
                    shift_iter = 0;
                    state = SHIFT;
                    break;

                case SHIFT:
                    if (shift_iter < APMULSIZE / 2) {
                        if (!A_found) {
                            if (regA.read()[APMULSIZE - 1] == SC_LOGIC_0) {
                                regA = regA.read() << 1;
                                counterA++;
                            } else {
                                A_found = true;
                            }
                        }
                        if (!B_found) {
                            if (regB.read()[APMULSIZE - 1] == SC_LOGIC_0) {
                                regB = regB.read() << 1;
                                counterB++;
                            } else {
                                B_found = true;
                            }
                        }
                        shift_iter++;
                        if (A_found && B_found) {
                            mul_opndA = regA.read().range(APMULSIZE - 1, APMULSIZE / 2);
                            mul_opndB = regB.read().range(APMULSIZE - 1, APMULSIZE / 2);
                            state = MULT_START;
                        }
                    } else {
                        mul_opndA = regA.read().range(APMULSIZE - 1, APMULSIZE / 2);
                        mul_opndB = regB.read().range(APMULSIZE - 1, APMULSIZE / 2);
                        state = MULT_START;
                    }
                    break;

                case MULT_START:
                    startB = SC_LOGIC_1;
                    state = MULT_WAIT_ASSERT;
                    break;

                case MULT_WAIT_ASSERT:
                    startB = SC_LOGIC_0;
                    state = MULT_WAIT;
                    break;

                case MULT_WAIT:
                    if (readyB.read() == SC_LOGIC_1) {
                        regO = product.read();
                        state = SHIFT_OUTPUT;
                    }
                    break;

                case SHIFT_OUTPUT:
                    {
                        sc_lv<APMULSIZE> shifted = regO.read() >> (counterA + counterB);
                        multW->write(shifted);
                        state = OUTPUT;
                    }
                    break;

                case OUTPUT:
                    readyA->write(SC_LOGIC_1);
                    state = IDLE;
                    break;
            }

            wait();
        }
    }
};