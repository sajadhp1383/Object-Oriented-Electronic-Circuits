#include "systemc.h"
#include <fstream>
#include <iostream>

SC_MODULE(MLP) {

    sc_in<sc_logic> start;
    sc_out<sc_logic> ready;

    sc_lv<8> weights[3][8];
    sc_lv<8> inputs[3];
    sc_lv<18> outputs[8];

    void evl() {
        ready.write(sc_logic_1);
        while (true) {
            wait();
            if (start.read() == sc_logic_1) {

                ready.write(sc_logic_0);
                wait(SC_ZERO_TIME);

                read_inputs();
                read_weights();

                for (int neuron = 0; neuron < 8; neuron++) {
                    sc_int<18> sum = 0;
                    for (int input = 0; input < 3; input++) {
                        sum += inputs[input].to_int() * weights[input][neuron].to_int();
                    }
                outputs[neuron] = sum;
                }

                write_outputs();
                
                ready.write(sc_logic_1);
            }
        }
    }

    void read_inputs() {
        std::ifstream infile("inputs.txt");
        for (int i = 0; i < 3; i++) {
            int val;
            infile >> val;
            inputs[i] = val ;
        }
        infile.close();
    }
    
    void read_weights() {
        std::ifstream infile("weights.txt");
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 8; j++) {
                int val;
                infile >> val;
                weights[i][j] = val ;
            }
        }
        infile.close();
    }

    void write_outputs() {
        std::ofstream outfile("outputs.txt");
        for (int i = 0; i < 8; i++) {
            outfile << outputs[i].to_int() << std::endl;
        }
        outfile.close();
    }

    SC_CTOR(MLP) {
        SC_THREAD(evl);
        sensitive << start.pos();
    }
};
