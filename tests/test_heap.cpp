#include <iostream>
#include "../src/ds/heap.h"

static int fails = 0;
void check(bool ok, const char* name) {
    std::cout << (ok ? "PASS " : "FAIL ") << name << "\n";
    if (!ok) fails++;
}

int main() {
    Heap<int> h;
    check(h.empty() && h.size() == 0, "starts empty");

    h.push(5); h.push(3); h.push(8); h.push(1);
    check(h.size() == 4, "size after 4 pushes");
    check(h.top() == 1, "top is the smallest");
    check(h.size() == 4, "top does not remove");
    check(h.pop() == 1, "pop 1");
    check(h.pop() == 3, "pop 3");
    check(h.pop() == 5, "pop 5");
    check(h.pop() == 8, "pop 8");
    check(h.empty(), "empty after popping all");

    Heap<int> d;
    d.push(2); d.push(2); d.push(1); d.push(2);
    check(d.pop() == 1, "duplicates: smallest first");
    check(d.pop() == 2 && d.pop() == 2 && d.pop() == 2, "duplicates all come out");

    Heap<int> m;
    m.push(10); m.push(4);
    check(m.pop() == 4, "interleaved 1");
    m.push(1); m.push(7);
    check(m.pop() == 1, "interleaved 2");
    check(m.pop() == 7, "interleaved 3");
    check(m.pop() == 10, "interleaved 4");

    Heap<int> big;
    for (int i = 0; i < 1000; i++) big.push((i * 7919) % 1000);
    bool sorted = true;
    int prev = -1;
    for (int i = 0; i < 1000; i++) {
        int x = big.pop();
        if (x < prev) sorted = false;
        prev = x;
    }
    check(sorted && big.empty(), "1000 items come out in sorted order");

    std::cout << (fails == 0 ? "ALL PASSED" : "SOME FAILED") << "\n";
    return fails;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_heap.cpp -o test_heap && ./test_heap