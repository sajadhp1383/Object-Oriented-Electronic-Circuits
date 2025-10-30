#include "EventTime.hpp"

class wire {
protected:
    static int numberOfWires;

public:
    char value;
    int eventTime;
    int activityCount = 0;
public:
    wire(char c, int d);
    wire();
    void put(char a, int d);
    void get(char& a, int& d);
    int activity();
};
