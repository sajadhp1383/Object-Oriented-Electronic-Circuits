#include "systemc.h"
#include <fstream>
#include <iostream>

SC_MODULE(MatMul) {
    sc_event startMMA, intrMMA;
    
    sc_lv<8> A[3];
    sc_lv<8> B[3][2];
    sc_lv<18> O[2];

    void evl() {
        while (true) {
            wait(startMMA);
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
            intrMMA.notify();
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
    }
};


int sc_main(int argc, char* argv[]) {
    MatMul matmul_inst("MatMul");

    matmul_inst.startMMA.notify(1, SC_NS);

    sc_start();
    std::cout << "Simulation done!" << std::endl;
    return 0;
}
