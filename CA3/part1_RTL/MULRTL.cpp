#include "systemc.h"
#include "iostream"
#include "cstdlib"
#include "ctime"  
#include "MULRTL.hpp"


#define NUM_TESTS 5

SC_MODULE(MUL_TB) {
    sc_clock clk;
    sc_signal<bool> rst;

    sc_signal<sc_logic> startB;
    sc_signal<sc_logic> readyB;
    sc_signal<sc_lv<MULSIZE> > Multiplicand, Multiplier;
    sc_signal<sc_lv<MULSIZE*2> > Product;

    MUL *mul_instance;

    SC_CTOR(MUL_TB) : clk("clk", 10, SC_NS) {
        mul_instance = new MUL("mul_instance");
        mul_instance->clk(clk);
        mul_instance->rst(rst);
        mul_instance->startB(startB);
        mul_instance->readyB(readyB);
        mul_instance->Multiplicand(Multiplicand);
        mul_instance->Multiplier(Multiplier);
        mul_instance->Product(Product);

        SC_THREAD(test_process);
        sensitive << clk.posedge_event();
    }

    void test_process() {
        std::srand(std::time(0));
        
        rst = false;
        wait(40,SC_NS);
        rst = true;
        startB = sc_logic_0;
        Multiplicand = 0;
        Multiplier = 0;
        wait(40,SC_NS);
        rst = false;
        wait(40,SC_NS);

        for (int i = 0; i < NUM_TESTS; i++) {
            unsigned int a = rand() % (1 << MULSIZE);
            unsigned int b = rand() % (1 << MULSIZE);
            unsigned int expected = a * b;
            
            Multiplicand = a;
            Multiplier = b;
            startB = sc_logic_1;
            wait(20, SC_NS);
            startB = sc_logic_0;
            
            while (readyB.read() == sc_logic_0) wait();
            wait(100, SC_NS);
            
            unsigned int result = Product.read().to_uint();
            cout << "Test " << (i+1) << ": " << a << " * " << b 
                 << " = " << result << " (Expected: " << expected << ")";
            
            if (result == expected) {
                cout << " - PASSED" << endl;
            } else {
                cout << " - FAILED" << endl;
            }
        }

        sc_stop();
    }
};

int sc_main(int argc, char* argv[]) {
    sc_set_time_resolution(1, SC_NS);

    MUL_TB tb("testbench");
    sc_trace_file *wf = sc_create_vcd_trace_file("mul_waveforms");

    sc_trace(wf, tb.clk, "clk");
    sc_trace(wf, tb.rst, "rst");
    sc_trace(wf, tb.startB, "startB");
    sc_trace(wf, tb.readyB, "readyB");
    sc_trace(wf, tb.Multiplicand, "Multiplicand");
    sc_trace(wf, tb.Multiplier, "Multiplier");
    sc_trace(wf, tb.Product, "Product");

    sc_start();
    sc_close_vcd_trace_file(wf);
    return 0;
}