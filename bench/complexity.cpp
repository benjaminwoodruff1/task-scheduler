#include "../include/PriorityQueue.h"
#include <iostream>
#include <vector>

struct BigOComparator {
    mutable size_t n = 0;
    bool operator()(const Signal &lhs, const Signal &rhs) const
    {
        n++;
        return lhs.priority < rhs.priority;
    }
};

int main() {
    std::vector<int> arr = {1000, 10000, 100000, 1000000};
    for (auto pushes : arr) {
        PriorityQueue<Signal, std::vector<Signal>, BigOComparator> pq;
        for (int item_priority = 1; item_priority <= pushes; ++item_priority) {
            pq.push(Signal("Task", item_priority, BACKGROUND_TASK));    
        }
        size_t push_comparisons = pq.value_comp().n;
        std::cout << "Comparisions: " << pq.value_comp().n << "    Comparisions / N: " << pq.value_comp().n / double(pushes) << std::endl;
        while (!pq.empty()) {
            pq.pop();
        }
        size_t pop_comparisons = pq.value_comp().n - push_comparisons;
        std::cout << "Pop Comparisions: " << pop_comparisons << "    Comparisions / N: " << pop_comparisons / double(pushes) << std::endl;
    }
}