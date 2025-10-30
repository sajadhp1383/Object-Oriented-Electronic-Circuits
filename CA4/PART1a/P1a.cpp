#include "systemc.h"
#include "P1a.hpp"

SC_MODULE(MLP_TB) {
    sc_clock clk;

    sc_signal<sc_logic> start;
    sc_signal<sc_logic> ready;

    MLP* mlp;

    SC_CTOR(MLP_TB) : clk("clk", 10, SC_NS) {
        mlp = new MLP("CUT");
        mlp->start(start);
        mlp->ready(ready);
        SC_THREAD(test_process);
        sensitive << clk.posedge_event();
    }

    void test_process() {
        start = sc_logic_1;
        wait(SC_ZERO_TIME);
        start = sc_logic_0;        
        wait(100 , SC_NS);
        sc_stop();
    }
};

int sc_main(int argc, char* argv[]) {
    sc_set_time_resolution(1, SC_NS);

    MLP_TB tb("testbench");
    sc_trace_file *wf = sc_create_vcd_trace_file("MLP_WAVE");

    sc_trace(wf, tb.clk, "clk");
    sc_trace(wf, tb.start, "start");
    sc_trace(wf, tb.ready, "ready");

    sc_start();
    sc_close_vcd_trace_file(wf);
    return 0;
}