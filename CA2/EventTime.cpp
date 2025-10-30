#include "EventTime.hpp"

int calculateEventTime(char lastValue, char newValue,
                       int in1LastEvent, int in2LastEvent, int gateDelay, int lastEvent) {
    if (lastValue == newValue)
        return lastEvent;
    else
        return gateDelay + max(in1LastEvent, in2LastEvent);
}

int calculateEventTime(char lastValue, char newValue,
                       int in1LastEvent, int gateDelay, int lastEvent) {
    if (lastValue == newValue)
        return lastEvent;
    else
        return gateDelay + in1LastEvent;
}
