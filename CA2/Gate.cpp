#include "Gate.hpp"

int gates::numberOfGates = 0;

gates::gates(wire& a, wire& w, int d) :
    i1(&a), o1(&w), gateDelay(d) {
    gateIdentifier = numberOfGates;
    numberOfGates++;
}
gates::gates(wire& a, wire& b, wire& w, int d) :
    i1(&a), i2(&b), o1(&w), gateDelay(d) {
    gateIdentifier = numberOfGates;
    numberOfGates++;
}

void gates::timingActivity2() {
    o1->eventTime = calculateEventTime(lastValue, o1->value,
                                       i1->eventTime, i2->eventTime, gateDelay, lastEvent);

    o1->activityCount = i1->activityCount + i2->activityCount +
                        ((lastValue == o1->value) ? 0 : 1);

    lastEvent = o1->eventTime;
    lastValue = o1->value;
}

void gates::timingActivity1() {
    o1->eventTime = calculateEventTime(lastValue, o1->value,
                                       i1->eventTime, gateDelay, lastEvent);

    o1->activityCount = i1->activityCount + ((lastValue == o1->value) ? 0 : 1);

    lastEvent = o1->eventTime;
    lastValue = o1->value;
}
