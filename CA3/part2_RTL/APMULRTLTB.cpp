#include <systemc.h>
#include <iostream>
#include "cstdlib"
#include "ctime"  
#include "APMULRTL.hpp"  

#define APMULSIZE 16
#define NUM_TESTS 5

SC_MODULE(APMUL_TB) {
    sc_clock clk;
    sc_signal<bool> rst;

    sc_signal<sc_logic> startA;
    sc_signal<sc_logic> readyA;
    sc_signal<sc_lv<APMULSIZE>> opndA, opndB;
    sc_signal<sc_lv<APMULSIZE>> multW;

    APMUL* APmul_instance;

    SC_CTOR(APMUL_TB) : clk("clk", 10, SC_NS){
        APmul_instance = new APMUL("mul_instance");
        APmul_instance->clk(clk);
        APmul_instance->rst(rst);
        APmul_instance->startA(startA);
        APmul_instance->readyA(readyA);
        APmul_instance->opndA(opndA);
        APmul_instance->opndB(opndB);
        APmul_instance->multW(multW);

        SC_THREAD(test_process);
        sensitive << clk.posedge_event();
    }

    void test_process() {
        std::srand(std::time(0));
        rst.write(false);
        wait(40, SC_NS);
        rst.write(true);
        wait(40, SC_NS);
        rst.write(false);
        wait(50, SC_NS);

        std::cout << "Starting Randomized Testing (" << NUM_TESTS << " cases)\n";
        for (int i = 0; i < NUM_TESTS; ++i) {
            
            unsigned int a = (rand() % (1 << MULSIZE)) * 64;
            unsigned int b = (rand() % (1 << MULSIZE)) * 128;
            unsigned int exact = a * b;

            opndA = a;
            opndB = b;

            startA.write(SC_LOGIC_1);
            wait(1, SC_NS);
            startA.write(SC_LOGIC_0);

            while (readyA.read() == SC_LOGIC_0) {
                wait();
            }
            sc_lv<APMULSIZE> result = multW.read();

            std::cout << "Test " << i << ": "
                      << "A=" << a << "  B= "<<b << " (" << exact << ")"<< "\n"
                      << "un approximate  = " << (sc_lv<16>((opndA.read().range(APMULSIZE - 1, APMULSIZE / 2).to_uint()) *
                                                       opndB.read().range(APMULSIZE - 1, APMULSIZE / 2).to_uint())) << "\n"
                      << "Approx          = " << result << " (" << (result.to_uint() << APMULSIZE) << ")\n"
                      << "complete result = " << sc_lv<32>(exact) << endl;

            wait(100, SC_NS);
        }
        sc_stop();
    }
};

int sc_main(int argc, char* argv[]) {
    sc_set_time_resolution(1, SC_NS);

    APMUL_TB tb("testbench");

    sc_trace_file* wf = sc_create_vcd_trace_file("apmul_waveforms");

    sc_trace(wf, tb.clk, "clk");
    sc_trace(wf, tb.rst, "rst");
    sc_trace(wf, tb.startA, "startA");
    sc_trace(wf, tb.readyA, "readyA");
    sc_trace(wf, tb.opndA, "opndA");
    sc_trace(wf, tb.opndB, "opndB");
    sc_trace(wf, tb.multW, "multW");

    sc_start();
    sc_close_vcd_trace_file(wf);

    return 0;
}