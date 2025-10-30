#pragma once


#include"global.hpp"
#include"channel.hpp"
SC_MODULE(MatMul) {
    sc_in<bool> startMMA;
    sc_out<bool> intrMMA;
    sc_port<channel_if> channel;

    void evl() {
        while (true) {
            wait(startMMA.posedge_event());

        
            array<sc_lv<8>, 9> input_seg;
            channel->get(input_seg);
            sc_int<8> A[3] = {
                input_seg[0].to_int(),
                input_seg[1].to_int(),
                input_seg[2].to_int()
            };

        
            array<sc_lv<8>, 9> weight_seg;
            channel->get(weight_seg);
            sc_int<8> B[3][2];
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 2; j++) {
                    B[i][j] = weight_seg[i*2 + j].to_int();
                }
            }

        
            sc_int<18> O[2] = {0, 0};
            for (int col = 0; col < 2; col++) {
                for (int row = 0; row < 3; row++) {
                    O[col] += A[row] * B[row][col];
                }
            }

        
            array<sc_lv<8>, 9> output_seg;
            output_seg[0] = O[0];
            output_seg[1] = O[1];
            for (int i = 2; i < 9; i++) {
                output_seg[i] = 0;
            }
            channel->put(output_seg);

        
            intrMMA.write(true);
            wait(SC_ZERO_TIME);
            intrMMA.write(false);
        }
    }

    SC_CTOR(MatMul) {
        SC_THREAD(evl);
        sensitive << startMMA;
    }
};
