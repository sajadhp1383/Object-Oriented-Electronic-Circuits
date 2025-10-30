#pragma once

#include"global.hpp"

class channel_if : virtual public sc_interface {
    public:
        virtual void put(const array<sc_lv<8>, 9>& data) = 0;
        virtual void get(array<sc_lv<8>, 9>& data) = 0;
    };
    
    class data_channel : public sc_channel, public channel_if {
    private:
        queue<array<sc_lv<8>, 9>> buffer;
        sc_event data_ready;
        mutex mtx;
        
    public:
        data_channel(sc_module_name name) : sc_channel(name) {}
    
        void put(const array<sc_lv<8>, 9>& data) override {
            lock_guard<mutex> lock(mtx);
            buffer.push(data);
            data_ready.notify();
        }
    
        void get(array<sc_lv<8>, 9>& data) override {
            lock_guard<mutex> lock(mtx);
            if(buffer.empty()) {
                wait(data_ready);
            }
            data = buffer.front();
            buffer.pop();
        }
    };