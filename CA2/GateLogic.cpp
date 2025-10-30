#include "GateLogic.hpp"


void andGate::evl() {
    if ((i1->value == '0') || (i2->value == '0'))
        o1->value = '0';
    else if ((i1->value == '1') && (i2->value == '1'))
        o1->value = '1';
    else
        o1->value = 'X';

    gates::timingActivity2();
}

void orGate::evl() {
    if ((i1->value == '1') || (i2->value == '1'))
        o1->value = '1';
    else if ((i1->value == '0') && (i2->value == '0'))
        o1->value = '0';
    else
        o1->value = 'X';

    timingActivity2();
}


void notGate::evl() {
    if (i1->value == '0')
        o1->value = '1';
    else if (i1->value == '1')
        o1->value = '0';
    else
        o1->value = 'X';

    timingActivity1();
}

void xorGate::evl() {
    if ((i1->value == '0' && i2->value == '1') || (i1->value == '1' && i2->value == '0'))
        o1->value = '1';
    else if ((i1->value == '0' && i2->value == '0') || (i1->value == '1' && i2->value == '1'))
        o1->value = '0';
    else
        o1->value = 'X';

    timingActivity2();
}



