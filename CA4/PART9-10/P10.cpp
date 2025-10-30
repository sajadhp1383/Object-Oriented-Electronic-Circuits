#include "channel.hpp"
#include "accelerator.hpp"


SC_MODULE(Processor) {
    sc_port<channel_if> channel;
    sc_out<bool> startMMA;
    sc_in<bool> intrMMA;

    array<sc_lv<8>, 3> input_vector;
    array<array<sc_lv<8>, 8>, 3> weight_matrix; 
    array<sc_lv<18>, 8> layer_output; 

    void run() {
        
        load_inputs();
        load_weights();

        
        compute_layer();

        
        write_outputs();
        sc_stop();
    }

    void compute_layer() {
        
        for (int block = 0; block < 4; block++) {
            
            array<sc_lv<8>, 9> input_segment;
            for (int i = 0; i < 3; i++) {
                input_segment[i] = input_vector[i];
            }
            for (int i = 3; i < 9; i++) {
                input_segment[i] = 0;
            }

            
            array<sc_lv<8>, 9> weight_segment;
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 2; j++) {
                    weight_segment[i*2 + j] = weight_matrix[i][block*2 + j];
                }
            }
            for (int i = 6; i < 9; i++) {
                weight_segment[i] = 0;
            }

            
            channel->put(input_segment);
            channel->put(weight_segment);

            
            startMMA.write(true);
            wait(SC_ZERO_TIME);
            startMMA.write(false);

            
            wait(intrMMA.posedge_event());

            
            array<sc_lv<8>, 9> output_segment;
            channel->get(output_segment);

            
            layer_output[block*2] = output_segment[0];
            layer_output[block*2 + 1] = output_segment[1];
        }
    }

    void load_inputs() {
        ifstream infile("inputs.txt");
        if (!infile) {
            cerr << "Error opening inputs.txt" << endl;
            sc_stop();
            return;
        }
        
        for (int i = 0; i < 3; i++) {
            int val;
            infile >> val;
            input_vector[i] = val;
        }
        infile.close();
    }

    void load_weights() {
        ifstream infile("weights.txt");
        if (!infile) {
            cerr << "Error opening weights.txt" << endl;
            sc_stop();
            return;
        }

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 8; j++) {
                int val;
                infile >> val;
                weight_matrix[i][j] = val;
            }
        }
        infile.close();
    }

    void write_outputs() {
        ofstream outfile("outputs.txt");
        if (!outfile) {
            cerr << "Error creating outputs.txt" << endl;
            return;
        }

        for (int i = 0; i < 8; i++) {
            outfile << layer_output[i].to_int() << endl;
        }
        outfile.close();
    }

    SC_CTOR(Processor) {
        SC_THREAD(run);
    }
};


int sc_main(int argc, char* argv[]) {
    
    data_channel channel("channel");
    MatMul accelerator("accelerator");
    Processor processor("processor");

    
    sc_signal<bool> start_sig, intr_sig;

    
    processor.channel(channel);
    processor.startMMA(start_sig);
    processor.intrMMA(intr_sig);

    accelerator.channel(channel);
    accelerator.startMMA(start_sig);
    accelerator.intrMMA(intr_sig);

    
    sc_start();

    return 0;
}