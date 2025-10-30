#include "systemc.h"
#include <fstream>
#include <iostream>

SC_MODULE(MatMul) {
    sc_in<sc_logic> start;
    sc_out<sc_logic> ready;
    
    sc_lv<8> A[3];
    sc_lv<8> B[3][2];
    sc_lv<18> O[2];

    void evl() {
        ready.write(sc_logic_1);
        while (true) {
            wait();
            if (start.read() == sc_logic_1) {
                ready.write(sc_logic_0);
                wait(SC_ZERO_TIME);

                read_inputs();
                read_weights();

                for (int col = 0; col < 2; col++) {
                    sc_int<18> sum = 0;
                    for (int row = 0; row < 3; row++) {
                        sum += A[row].to_int() * B[row][col].to_int();
                    }
                    O[col] = sum;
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
            A[i] = val;
        }
        infile.close();
    }
    
    void read_weights() {
        std::ifstream infile("weights.txt");
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 2; j++) {
                int val;
                infile >> val;
                B[i][j] = val;
            }
        }
        infile.close();
    }

    void write_outputs() {
        std::ofstream outfile("outputs.txt");
        for (int i = 0; i < 2; i++) {
            outfile << O[i].to_int() << std::endl;
        }
        outfile.close();
    }

    SC_CTOR(MatMul) {
        SC_THREAD(evl);
        sensitive << start.pos();
    }
};

int sc_main(int argc, char* argv[]) {
    sc_signal<sc_logic> start_sig;
    sc_signal<sc_logic> ready_sig;

    MatMul matmul_inst("MatMul");
    matmul_inst.start(start_sig);
    matmul_inst.ready(ready_sig);


    sc_start(1, SC_NS);


    start_sig.write(SC_LOGIC_1);
    sc_start(1, SC_NS);


    while (ready_sig.read() != SC_LOGIC_1) {
        sc_start(1, SC_NS);
    }

    cout << "Simulation finished." << endl;
    return 0;
}