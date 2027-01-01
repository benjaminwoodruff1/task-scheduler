#include "PriorityQueue.h"

struct BigOComparator {
    mutable size_t n = 0;
    bool operator()(const Signal &lhs, const Signal &rhs) const
    {
        n++;
        return lhs.priority < rhs.priority;
    }
};
