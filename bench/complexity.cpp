#include "../include/PriorityQueue.h"
#include <iostream>

struct BigOComparator {
    mutable size_t n = 0;
    bool operator()(const Signal &lhs, const Signal &rhs) const
    {
        n++;
        return lhs.priority < rhs.priority;
    }
};

int main() {
    PriorityQueue<Signal, std::vector<Signal>, BigOComparator> pq;
    for (int item_priority = 1; item_priority <= 7; ++item_priority) {
        pq.push(Signal("Task", item_priority, BACKGROUND_TASK));    
    }
    std::cout << pq.value_comp().n << std::endl;
}