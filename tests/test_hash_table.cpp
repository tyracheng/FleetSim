#include <iostream>
#include "../src/ds/hash_table.h"

static int fails = 0;
void check(bool ok, const char* name) {
    std::cout << (ok ? "PASS " : "FAIL ") << name << "\n";
    if (!ok) fails++;
}

int main() {
    HashTable<int> h;
    check(h.empty() && h.size() == 0, "starts empty");

    h.put(1, 100);
    h.put(2, 200);
    int v = 0;
    check(h.size() == 2, "size after 2 puts");
    check(h.get(1, v) && v == 100, "get 1");
    check(h.get(2, v) && v == 200, "get 2");
    check(!h.get(3, v), "get missing returns false");

    h.put(1, 111);
    check(h.size() == 2, "overwrite keeps size");
    check(h.get(1, v) && v == 111, "overwrite changes value");

    check(h.contains(2) && !h.contains(99), "contains");

    check(h.remove(2) && !h.contains(2), "remove existing");
    check(h.size() == 1, "size after remove");
    check(!h.remove(2), "remove missing returns false");

    h.put(-5, 55);
    check(h.get(-5, v) && v == 55, "negative key");

    HashTable<int> c;
    for (int i = 0; i < 8 * 10; i++) c.put(i * 8, i);
    check(c.size() == 80, "same-bucket keys all stored");
    check(c.get(8 * 79, v) && v == 79, "chain lookup works");
    check(c.remove(8 * 40) && !c.contains(8 * 40), "remove from middle of chain");

    HashTable<int> big;
    for (int i = 0; i < 1000; i++) big.put(i, i * 2);
    check(big.size() == 1000, "1000 puts");
    bool all = true;
    for (int i = 0; i < 1000; i++)
        if (!big.get(i, v) || v != i * 2) all = false;
    check(all, "all 1000 survive resizing");
    check(big.load_factor() <= 2.0, "load factor stays bounded");

    std::cout << (fails == 0 ? "ALL PASSED" : "SOME FAILED") << "\n";
    return fails;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_hash_table.cpp -o test_hash_table && ./test_hash_table