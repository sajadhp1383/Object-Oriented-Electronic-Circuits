#include "Wire.hpp"

int wire::numberOfWires = 0;

wire::wire(char c, int d) : value(c), eventTime(d) {}

wire::wire() {
    activityCount++;
}

void wire::put(char a, int d) {
    value = a;
    eventTime = d;
    activityCount++;
}

void wire::get(char& a, int& d) {
    a = value;
    d = eventTime;
}

int wire::activity() {
    return activityCount;
}
