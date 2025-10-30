#ifndef SIMULATION_CONTEXT_HPP  
#define SIMULATION_CONTEXT_HPP

#include <queue>
#include <functional>  

class Wire;
class gates;

struct SimEvent {
    int time;
    Wire* target;
    char newValue;

    
    bool operator>(const SimEvent& other) const {
        return time > other.time;
    }
};

class SimulationContext {
public:
    static int current_time;
    
    static std::priority_queue<SimEvent, 
                              std::vector<SimEvent>,
                              std::greater<SimEvent>> eventQueue;
};

#endif 