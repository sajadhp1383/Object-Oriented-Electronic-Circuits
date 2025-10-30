#include "systemc.h"
#define MULSIZE 8

SC_MODULE(MUL) {
    sc_in_clk clk;
    sc_in<bool> rst;

    sc_port<sc_signal_in_if<sc_logic>> startB;
    sc_port<sc_signal_out_if<sc_logic>> readyB;
    sc_port<sc_signal_in_if<sc_lv<MULSIZE>>> Multiplicand, Multiplier;
    sc_port<sc_signal_out_if<sc_lv<MULSIZE*2>>> Product;

    enum states {IDLE, LOAD, COMPUTE, DONE};
    sc_signal<states> present_state, next_state;

    sc_signal<bool> load_inputs;
    sc_signal<bool> compute_enable;
    sc_signal<bool> computation_done;
    sc_signal<sc_lv<MULSIZE>> multiplicand_reg;
    sc_signal<sc_lv<MULSIZE>> multiplier_reg;
    sc_signal<sc_lv<MULSIZE*2>> product_reg;
    sc_signal<int> bit_counter;

    SC_CTOR(MUL) {
        SC_THREAD(controller_state_update);
        sensitive << clk.pos();
        reset_signal_is(rst, true);

        SC_THREAD(controller_state_logic);
        sensitive << present_state << startB << computation_done;

        SC_THREAD(datapath);
        sensitive << clk.pos();
        reset_signal_is(rst, true);
    }

    void controller_state_update() {
        while (true) {
            if (rst.read() == true) {
                present_state.write(IDLE);
            }
            else {
                present_state.write(next_state.read());
            }
            wait();
        }
    }

    void controller_state_logic() {
        while (true) {
            switch (present_state.read()) {
                case IDLE:
                    readyB->write(sc_logic_1);
                    load_inputs.write(false);
                    compute_enable.write(false);
                    
                    if (startB->read() == sc_logic_1) {
                        next_state.write(LOAD);
                    }
                    else {
                        next_state.write(IDLE);
                    }
                    break;
                
                case LOAD:
                    readyB->write(sc_logic_0);
                    load_inputs.write(true);
                    compute_enable.write(false);
                    next_state.write(COMPUTE);
                    break;
                
                case COMPUTE:
                    load_inputs.write(false);
                    compute_enable.write(true);
                    
                    if (computation_done.read()) {
                        next_state.write(DONE);
                    }
                    else {
                        next_state.write(COMPUTE);
                    }
                    break;
                
                case DONE:
                    Product->write(product_reg.read());
                    readyB->write(sc_logic_1);
                    load_inputs.write(false);
                    compute_enable.write(false);
                    next_state.write(IDLE);
                    break;
            }
            wait();
        }
    }

    void datapath() {
        while (true) {
            if (rst.read() == true) {
                product_reg.write(0);
                multiplicand_reg.write(0);
                multiplier_reg.write(0);
                bit_counter.write(0);
                computation_done.write(false);
                wait();
            }
            else {
                if (load_inputs.read()) {
                    multiplicand_reg.write(Multiplicand->read());
                    multiplier_reg.write(Multiplier->read());
                    product_reg.write(0);
                    bit_counter.write(0);
                    computation_done.write(false);
                }
                else if (compute_enable.read()) {
                    if (bit_counter.read() < MULSIZE) {
                        if (multiplier_reg.read()[bit_counter.read()] == sc_logic_1) {
                            sc_lv<MULSIZE*2> shifted_mcand = multiplicand_reg.read();
                            shifted_mcand = shifted_mcand.to_uint() << bit_counter.read();
                            product_reg.write(product_reg.read().to_uint() + shifted_mcand.to_uint());
                        }
                        bit_counter.write(bit_counter.read() + 1);
                    }
                    else {
                        computation_done.write(true);
                    }
                }
                wait();
            }
        }
    }
};