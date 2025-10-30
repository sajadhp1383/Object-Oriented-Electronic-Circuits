#include <systemc.h>
#include <array>
#include <stack>
using namespace std;

class channel_if : virtual public sc_interface {
public:
    virtual void put(array<sc_lv<8>, 9> data) = 0;
    virtual void get(array<sc_lv<8>, 9>& data) = 0;
};

class data_channel : public sc_channel, public channel_if {
private:
    stack<array<sc_lv<8>, 9>> buffer;
    sc_event data_ready;
    
public:
    data_channel(sc_module_name name) : sc_channel(name) {}

    void put(array<sc_lv<8>, 9> data) override {
        buffer.push(data);
        data_ready.notify();
    }

    void get(array<sc_lv<8>, 9>& data) override {
        if(buffer.empty()) {
            wait(data_ready);
        }
        data = buffer.top();
        buffer.pop();
    }
};