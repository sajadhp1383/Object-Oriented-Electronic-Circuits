#include <systemc.h>
#include "APMUL_BFM.hpp"

SC_MODULE(APMULBFM_TB) {
    sc_clock clk;
    sc_signal<bool> rst;

    sc_signal<sc_logic> startA;
    sc_signal<sc_logic> readyA;
    sc_signal<sc_lv<APMULSIZE> > opndA, opndB;
    sc_signal<sc_lv<APMULSIZE> > multW;

    APMULBFM *APmul_instance;

    SC_CTOR(APMULBFM_TB) : clk("clk", 10, SC_NS) {
        APmul_instance = new APMULBFM("mul_instance");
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

        rst = false;
        wait(40,SC_NS);
        rst = true;
        startA = sc_logic_0;
        wait(40,SC_NS);
        rst = false;
        wait(50,SC_NS);

        opndA = 128*4;
        opndB = 1024;
        wait(20,SC_NS);
        startA = sc_logic_1;
        wait(10 , SC_NS);
        startA = sc_logic_0;
        wait();
        while (readyA.read() == sc_logic_0) wait();
        wait(100 , SC_NS);

        opndA = 128;
        opndB = 1024;
        wait(20,SC_NS);
        startA = sc_logic_1;
        wait(10 , SC_NS);
        startA = sc_logic_0;
        wait();
        while (readyA.read() == sc_logic_0) wait();
        wait(100 , SC_NS);

        sc_stop();
    }
};

int sc_main(int argc, char* argv[]) {
    sc_set_time_resolution(1, SC_NS);

    APMULBFM_TB tb("testbench");
    sc_trace_file *wf = sc_create_vcd_trace_file("apmul_BFM_waveforms");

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