#include <iostream>
#include "../src/ds/queue.h"

int main() {
    Queue<int> queue;
    std::cout << (queue.empty() ? "PASS" : "FAIL") << ": queue is initially empty\n";
    
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    std::cout << (queue.size() == 3 ? "PASS" : "FAIL") << ": queue is size 3\n";
    std::cout << (queue.front() == 1 ? "PASS" : "FAIL") << ": queue front is 1\n";

    queue.dequeue();
    std::cout << (queue.front() == 2 ? "PASS" : "FAIL") << ": queue front is 2\n";
    queue.dequeue();
    std::cout << (queue.front() == 3 ? "PASS" : "FAIL") << ": queue front is 3\n";
    queue.dequeue();
    std::cout << (queue.empty() ? "PASS" : "FAIL") << ": queue is now empty\n";

    return 0;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_queue.cpp -o test_queue && ./test_queue