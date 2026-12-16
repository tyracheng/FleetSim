#include <iostream>
#include "../src/ds/avl.h"

void check(bool cond, const char* msg) {
    std::cout << (cond ? "PASS" : "FAIL") << ": " << msg << "\n";
}

// true if the list has `expected` items in strictly increasing order
bool sorted_with_size(LinkedList<int>& out, int expected) {
    if (out.size() != expected) { return false; }
    if (expected == 0) { return true; }
    bool ok = true;
    int prev = out.front();
    out.pop_front();
    while (!out.empty()) {
        if (out.front() <= prev) { ok = false; }
        prev = out.front();
        out.pop_front();
    }
    return ok;
}

int main() {
    // basics
    {
        AVL<int> t;
        check(t.empty(), "new tree is empty");
        check(t.size() == 0, "new tree has size 0");
        check(t.height() == 0, "empty tree has height 0");
        t.insert(5); t.insert(3); t.insert(8);
        check(t.size() == 3, "size 3 after 3 inserts");
        t.insert(5);
        check(t.size() == 3, "duplicate is ignored");
        check(t.contains(3) && t.contains(8), "contains inserted keys");
        check(!t.contains(7), "does not contain 7");
        check(t.height() == 2, "height 2 for 5, 3, 8");
    }

    // left-left case: sorted descending triple needs one right rotation
    {
        AVL<int> t;
        t.insert(3); t.insert(2); t.insert(1);
        check(t.height() == 2, "left-left: 3, 2, 1 rebalances to height 2");
        LinkedList<int> out; t.in_order(out);
        check(sorted_with_size(out, 3), "left-left: still sorted");
    }

    // right-right case: one left rotation
    {
        AVL<int> t;
        t.insert(1); t.insert(2); t.insert(3);
        check(t.height() == 2, "right-right: 1, 2, 3 rebalances to height 2");
        LinkedList<int> out; t.in_order(out);
        check(sorted_with_size(out, 3), "right-right: still sorted");
    }

    // left-right case: double rotation
    {
        AVL<int> t;
        t.insert(3); t.insert(1); t.insert(2);
        check(t.height() == 2, "left-right: 3, 1, 2 rebalances to height 2");
        LinkedList<int> out; t.in_order(out);
        check(sorted_with_size(out, 3), "left-right: still sorted");
    }

    // right-left case: double rotation
    {
        AVL<int> t;
        t.insert(1); t.insert(3); t.insert(2);
        check(t.height() == 2, "right-left: 1, 3, 2 rebalances to height 2");
        LinkedList<int> out; t.in_order(out);
        check(sorted_with_size(out, 3), "right-left: still sorted");
    }

    // sorted inserts: the case that breaks a plain BST
    {
        AVL<int> t;
        for (int i = 1; i <= 15; i++) t.insert(i);
        check(t.size() == 15, "size 15 after inserting 1..15");
        check(t.height() == 4, "1..15 gives a perfect tree of height 4");
        LinkedList<int> out; t.in_order(out);
        check(sorted_with_size(out, 15), "1..15 in_order is sorted");
    }

    // reverse sorted inserts
    {
        AVL<int> t;
        for (int i = 15; i >= 1; i--) t.insert(i);
        check(t.height() == 4, "15..1 also gives height 4");
    }

    // a big sorted run should stay short
    {
        AVL<int> t;
        for (int i = 1; i <= 1000; i++) t.insert(i);
        check(t.height() <= 12, "1000 sorted inserts stay under height 12");
        LinkedList<int> out; t.in_order(out);
        check(sorted_with_size(out, 1000), "1000 keys in_order is sorted");
    }

    // mixed order
    {
        AVL<int> t;
        int keys[] = {50, 20, 70, 10, 30, 60, 80, 25, 35, 5, 65, 75};
        for (int k : keys) t.insert(k);
        check(t.size() == 12, "mixed inserts size 12");
        LinkedList<int> out; t.in_order(out);
        check(sorted_with_size(out, 12), "mixed inserts in_order is sorted");
        check(t.height() <= 5, "mixed inserts stay balanced");
    }

    return 0;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_avl.cpp -o test_avl && ./test_avl