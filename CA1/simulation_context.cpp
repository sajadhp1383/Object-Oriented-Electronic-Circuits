#include "simulation_context.hpp"


int SimulationContext::current_time = 0;
std::priority_queue<SimEvent, 
                   std::vector<SimEvent>,
                   std::greater<SimEvent>> SimulationContext::eventQueue;