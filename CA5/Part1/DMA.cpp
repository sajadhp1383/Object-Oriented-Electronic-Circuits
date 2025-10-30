#include <systemc.h>
#include <iostream>
#include "Bus.h"


SC_MODULE(DMA)
{
    sc_lv<16> tempReg;

    sc_lv<16> fromAddress; // Address to copy from
    sc_lv<16> byteCount;   // Number of bytes to copy
    sc_lv<16> burstSize;   // burst size
    sc_lv<16> toAddress;   // Address to copy to
    sc_lv<16> controlReg;  // ...|RD|WR|Start, WR : Mem -> MMA , RD : MMA -> Mem
    sc_lv<16> statusReg;   // ...|RD Done|WR Done

    sc_in<sc_logic> clk;

    // Master port for accessing the memory

    sc_out<sc_lv<16>> i_addr;
    sc_in<sc_lv<16>> i_in;
    sc_out<sc_lv<16>> i_out;
    sc_out<sc_logic> i_wr;
    sc_out<sc_logic> i_rd;
    sc_in<sc_logic> i_ready;

    // Config port
    
    sc_in<sc_logic> t_cs;
    sc_in<sc_lv<16>> t_addr;
    sc_in<sc_lv<16>> t_in;
    sc_out<sc_lv<16>> t_out;
    sc_in<sc_logic> t_wr;
    sc_in<sc_logic> t_rd;
    sc_out<sc_logic> t_ready;

    // Signals between DMA and MMA
    sc_out<sc_lv<16>> mmaAddr;
    sc_out<sc_lv<16>> mmaIn;
    sc_in<sc_lv<16>> mmaOut;
    sc_out<sc_logic> mmaWR;
    sc_out<sc_logic> mmaRD;

    // Interrupt to PIC
    sc_out<sc_logic> interrupt;

    SC_CTOR(DMA)
    {

        SC_THREAD(eval);
        sensitive << clk;
        SC_THREAD(evalConf);
        sensitive << clk;
    }

    void evalConf()
    {
        while (true)
        {
            t_ready = sc_logic_1;
            // Wait for CS
            do
            {
                wait(clk->posedge_event());
            } while (t_cs != '1');
            t_ready = sc_logic_0;
            t_out = 0;
            if (t_wr == '1')
            {
                wait(clk->posedge_event());
                cout << "configuring DMA" << endl;
                if (t_addr.read().to_uint() == 0) // Address 0 => control register
                {
                    controlReg = t_in;
                }
                else if (t_addr.read().to_uint() == 1) // Address 1 => from register
                {
                    fromAddress = t_in;
                }
                else if (t_addr.read().to_uint() == 2) // Address 2 => to register
                {
                    toAddress = t_in;
                }
                else if (t_addr.read().to_uint() == 3) // Address 3 => size register
                {
                    byteCount = t_in;
                }
                else if (t_addr.read().to_uint() == 4) // Address 4 => burst register
                {
                    burstSize = t_in;
                }

            }
            else if (t_rd == '1')
            {
                if (t_addr.read().to_uint() == 0) // Address 0 => control register
                {
                    t_out = controlReg;
                }
                else if (t_addr.read().to_uint() == 1) // Address 1 => from register
                {
                    t_out = fromAddress;
                }
                else if (t_addr.read().to_uint() == 2) // Address 2 => to register
                {
                    t_out = toAddress;
                }
                else if (t_addr.read().to_uint() == 3) // Address 3 => size register
                {
                    t_out = byteCount;
                }
                else if (t_addr.read().to_uint() == 4) // Address 4 => status register
                {
                    t_out = statusReg;
                }
                else if (t_addr.read().to_uint() == 5) // Address 5 => burst register
                {
                    t_out = burstSize;
                }
            }
             
            t_ready = sc_logic_1;
        }
    }

    void eval()
    {
        controlReg = 0;
        statusReg = 0;
        interrupt = sc_logic_0;
        i_addr = 0;
        i_out = 0;
        i_rd = sc_logic_0;
        i_wr = sc_logic_0;
        mmaAddr = 0;
        mmaIn = 0;
        mmaWR = sc_logic_0;
        mmaRD = sc_logic_0;
        while (true)
        {

            // Wait for start
            do
            {
                wait(clk->posedge_event());
            } while (controlReg[0] == '0');

            // Set start,done and interrupt to zero
            controlReg[0] = sc_logic_0;
            statusReg = 0;
            interrupt = sc_logic_0;
            i_addr = 0;
            i_out = 0;
            i_rd = sc_logic_0;
            i_wr = sc_logic_0;
            mmaAddr = 0;
            mmaIn = 0;
            mmaWR = sc_logic_0;
            mmaRD = sc_logic_0;

            uint16_t burst_size = (burstSize.to_uint() == 0) ? 1 : burstSize.to_uint();

            // For each byte do the transfer
            for (int addrOffset = 0; addrOffset < byteCount.to_uint(); addrOffset = addrOffset + burst_size)
            {
                int current_burst_size = burst_size;
                if (addrOffset + burst_size > byteCount.to_uint()) {
                    current_burst_size = byteCount.to_uint() - addrOffset;
                }

                // cout << "dma : " <<  addrOffset << endl;
                if (controlReg[1] == '1') //WR Write  Mem -> MMA
                {

                    for (int burstOffset = 0; burstOffset < current_burst_size; burstOffset++) {

                        // Set the memory address and control signals
                        i_addr = fromAddress.to_uint() + addrOffset + burstOffset;
                        i_wr = sc_logic_0;
                        i_rd = sc_logic_1;

                        // Wait for the operation to finish
                        do
                        {
                            wait(clk->posedge_event());
                        } while (i_ready != '1');

                        // Save the result
                        tempReg = i_in;
                        i_rd = sc_logic_0;

                        // Set the destination address and control signals
                        mmaAddr = toAddress.to_uint() + addrOffset + burstOffset;
                        mmaRD = sc_logic_0;
                        mmaWR = sc_logic_1;
                        mmaIn = tempReg;

                        // Write the data in one clock
                        wait(clk->posedge_event());
                        mmaWR = sc_logic_0;
                    }

                 
                }
                else if (controlReg[2] == '1') //RD Read MMA -> Mem
                {
                    
                    for (int burstOffset = 0; burstOffset < current_burst_size; burstOffset++) {

                        // Set the source address and control signals
                        mmaAddr = fromAddress.to_uint() + addrOffset + burstOffset;
                        mmaRD = sc_logic_1;
                        mmaWR = sc_logic_0;

                        // Read the data in two clock
                        wait(clk->posedge_event());  
                        wait(clk->posedge_event());  

                        tempReg = mmaOut;
                        mmaRD = sc_logic_0;

                        // Set the memory destination address and control signals and data
                        i_addr = toAddress.to_uint() + addrOffset + burstOffset;
                        i_wr = sc_logic_1;
                        i_rd = sc_logic_0;
                        i_out = tempReg;

                        // Wait for operation to finish
                        do
                        {
                            wait(clk->posedge_event());
                        } while (i_ready != '1');

                        i_wr = sc_logic_0;
                    }
                }
                if (addrOffset + current_burst_size < byteCount.to_uint()) {
                    wait(clk->posedge_event());
                }
            }

            if(controlReg[2] == '0')
                statusReg = 1; // If it was WR operation, set status to WR done
            else
                statusReg = 2; // If it was RD operation, set status to RD done
          

            // Issue interrupt for one clock
            interrupt = sc_logic_1;
            wait(clk->posedge_event());
            interrupt = sc_logic_0;
        }
    }
};