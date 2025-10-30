#include "gate.hpp"
#include "wire.hpp"
#include "simulation_context.hpp"

using namespace std;


void Or::evl() {
    const char a = i1->value();
    const char b = i2->value();
    char result;

    if (a == ONE || b == ONE) result = ONE;
    else if (a == UNKNOWN || b == UNKNOWN) result = UNKNOWN;
    else result = ZERO;

    scheduleEventIfChanged(result);
}


void And::evl() {
    const char a = i1->value();
    const char b = i2->value();
    char result;

    if (a == ZERO || b == ZERO) result = ZERO;
    else if (a == UNKNOWN || b == UNKNOWN) result = UNKNOWN;
    else result = ONE;

    scheduleEventIfChanged(result);
}


void Not::evl() {
    const char a = i1->value();
    char result = (a == UNKNOWN) ? UNKNOWN : (a == ONE ? ZERO : ONE);
    scheduleEventIfChanged(result);
}


void Nand::evl() {
    const char a = i1->value();
    const char b = i2->value();
    char result;

    if (a == ZERO || b == ZERO) result = ONE;
    else if (a == UNKNOWN || b == UNKNOWN) result = UNKNOWN;
    else result = ZERO;

    scheduleEventIfChanged(result);
}


void Nor::evl() {
    const char a = i1->value();
    const char b = i2->value();
    char result;

    if (a == ZERO && b == ZERO) result = ONE;
    else if (a == UNKNOWN || b == UNKNOWN) result = UNKNOWN;
    else result = ZERO;

    scheduleEventIfChanged(result);
}


void Xor::evl() {
    const char a = i1->value();
    const char b = i2->value();
    char result = (a == UNKNOWN || b == UNKNOWN) ? UNKNOWN : (a != b ? ONE : ZERO);
    scheduleEventIfChanged(result);
}


void Or_3::evl() {
    const char a = i1->value();
    const char b = i2->value();
    const char c = i3->value();
    char result;

    if (a == ONE || b == ONE || c == ONE) result = ONE;
    else if (a == UNKNOWN || b == UNKNOWN || c == UNKNOWN) result = UNKNOWN;
    else result = ZERO;

    scheduleEventIfChanged(result);
}


void Or_4::evl() {
    const char a = i1->value();
    const char b = i2->value();
    const char c = i3->value();
    const char d = i4->value();
    char result;

    if (a == ONE || b == ONE || c == ONE || d == ONE) result = ONE;
    else if (a == UNKNOWN || b == UNKNOWN || c == UNKNOWN || d == UNKNOWN) result = UNKNOWN;
    else result = ZERO;

    scheduleEventIfChanged(result);
}


void And_3::evl() {
    const char a = i1->value();
    const char b = i2->value();
    const char c = i3->value();
    char result;

    if (a == ZERO || b == ZERO || c == ZERO) result = ZERO;
    else if (a == UNKNOWN || b == UNKNOWN || c == UNKNOWN) result = UNKNOWN;
    else result = ONE;

    scheduleEventIfChanged(result);
}


void gates::introduce() {
    cout << name << "- out: " << o1->getName() 
         << " in: " << i1->getName() << " " << i2->getName() << endl;
}

void gates::printValues() {
    cout << name << " : " 
         << i1->getName() << "." << i1->value() << " "
         << i2->getName() << "." << i2->value() << " "
         << o1->getName() << "." << o1->value() << endl;
}


void gates::scheduleEventIfChanged(char newValue) {
    if (newValue != o1->value()) {
        SimEvent e{SimulationContext::current_time + gateDelay, o1, newValue};
        SimulationContext::eventQueue.push(e);
    }
}