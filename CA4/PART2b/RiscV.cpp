#include <iostream>
#include <fstream>
#include <cstdint>

const int NUM_INPUTS = 3;
const int NUM_NEURONS = 8;

int8_t inputs[NUM_INPUTS];
int8_t weights[NUM_INPUTS][NUM_NEURONS];
int32_t outputs[NUM_NEURONS]; // 18-bit result fits in 32-bit int

void read_inputs(const char* filename) {
    std::ifstream infile(filename);
    for (int i = 0; i < NUM_INPUTS; i++) {
        int val;
        infile >> val;
        inputs[i] = static_cast<int8_t>(val);
    }
    infile.close();
}

void read_weights(const char* filename) {
    std::ifstream infile(filename);
    for (int i = 0; i < NUM_INPUTS; i++) {
        for (int j = 0; j < NUM_NEURONS; j++) {
            int val;
            infile >> val;
            weights[i][j] = static_cast<int8_t>(val);
        }
    }
    infile.close();
}

void write_outputs(const char* filename) {
    std::ofstream outfile(filename);
    for (int i = 0; i < NUM_NEURONS; i++) {
        outfile << outputs[i] << std::endl;
    }
    outfile.close();
}

void compute_layer() {
    for (int neuron = 0; neuron < NUM_NEURONS; neuron++) {
        int32_t sum = 0;
        for (int i = 0; i < NUM_INPUTS; i++) {
            sum += static_cast<int32_t>(inputs[i]) * static_cast<int32_t>(weights[i][neuron]);
        }
        outputs[neuron] = sum;
    }
}

int main() {
    read_inputs("inputs.txt");
    read_weights("weights.txt");

    compute_layer();

    write_outputs("outputs.txt");

    return 0;
}
