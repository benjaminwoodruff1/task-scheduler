#include <gtest/gtest.h>
#include <string>
#include <array>
#include <random>
#include "../include/PriorityQueue.h"

template <std::size_t N>
std::array<int, N> generateRandomArray() {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 100);

    std::array<int, N> random_large_array;
    for (int& num : random_large_array) {
        num = dist(gen);
    }

    return random_large_array;
}

// Test Size of PQ
TEST(PQTest, TestSize) {
    PriorityQueue<Signal> pq;
    EXPECT_TRUE(pq.empty());

    pq.push(Signal("Task", 5, BACKGROUND_TASK));
    EXPECT_EQ(pq.size(), 1);

    for (auto i = 0; i < 100; i++) {
        pq.push(Signal("Task" + std::to_string(i+1), i+1, BACKGROUND_TASK));
    }
    // Should be 101 because the pre-existing size is already 1 and you add 100 more.
    EXPECT_EQ(pq.size(), 101);
    // Should be Task100
    EXPECT_EQ(pq.top().name, "Task100");

    while (pq.size() > 1) {
        pq.pop();
    }
    EXPECT_EQ(pq.size(), 1);
    EXPECT_EQ(pq.top().name, "Task1");
}

// Make sure that it can handle a random list of pushes
TEST(PQTest, OrderTest) {
    PriorityQueue<Signal> pq;

    auto arr = generateRandomArray<10000>();

    // Fill pq
    for (auto idx = 0; idx < arr.size(); ++idx) {
        pq.push(Signal("RandomItem" + std::to_string(idx + 1), arr[idx], BACKGROUND_TASK));
    }

    // Test order
    int prevPriority = pq.top().priority;
    pq.pop();
    while (!pq.empty())
    {
        int currentPriority = pq.top().priority;
        EXPECT_GE(prevPriority, currentPriority);
        prevPriority = currentPriority;
        pq.pop();
    }
}