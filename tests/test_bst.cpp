#include <iostream>
#include "../src/ds/bst.h"

void check(bool cond, const char* msg) {
    std::cout << (cond ? "PASS" : "FAIL") << ": " << msg << "\n";
}

int main() {
    // empty tree
    {
        BST<int> t;
        check(t.empty(), "new tree is empty");
        check(t.size() == 0, "new tree has size 0");
        check(!t.contains(5), "empty tree does not contain 5");
        check(t.height() == 0, "empty tree has height 0");
        t.remove(5);
        check(t.size() == 0, "removing from an empty tree does nothing");
    }

    // insert, size, duplicates
    {
        BST<int> t;
        t.insert(5); t.insert(3); t.insert(8); t.insert(1);
        check(t.size() == 4, "size 4 after 5, 3, 8, 1");
        t.insert(5);
        check(t.size() == 4, "duplicate 5 is ignored");
        check(!t.empty(), "tree is not empty");
    }

    // contains
    {
        BST<int> t;
        t.insert(5); t.insert(3); t.insert(8); t.insert(1);
        check(t.contains(5), "contains root 5");
        check(t.contains(1), "contains deep key 1");
        check(t.contains(8), "contains right child 8");
        check(!t.contains(7), "does not contain 7");
        check(!t.contains(0), "does not contain 0 (smaller than all)");
        check(!t.contains(99), "does not contain 99 (larger than all)");
    }

    // height
    {
        BST<int> t;
        t.insert(5); t.insert(3); t.insert(8); t.insert(1);
        check(t.height() == 3, "height 3 for 5, 3, 8, 1");

        BST<int> chain;
        for (int i = 1; i <= 5; i++) chain.insert(i);
        check(chain.height() == 5, "sorted inserts 1..5 give height 5");
    }

    // remove a leaf
    {
        BST<int> t;
        t.insert(5); t.insert(3); t.insert(8); t.insert(1);
        t.remove(1);
        check(!t.contains(1), "leaf 1 removed");
        check(t.size() == 3, "size 3 after removing leaf");
        check(t.contains(5) && t.contains(3) && t.contains(8), "others still there");
    }

    // remove a node with one child
    {
        BST<int> t;
        t.insert(5); t.insert(3); t.insert(8); t.insert(1);   // 3 has only a left child (1)
        t.remove(3);
        check(!t.contains(3), "one-child node 3 removed");
        check(t.contains(1), "its child 1 is still reachable");
        check(t.size() == 3, "size 3 after removing one-child node");
    }

    // remove a node with two children
    {
        BST<int> t;
        t.insert(5); t.insert(3); t.insert(8); t.insert(1);
        t.insert(4); t.insert(7); t.insert(9);
        t.remove(5);                                        // root has two children
        check(!t.contains(5), "two-child root 5 removed");
        check(t.contains(1) && t.contains(3) && t.contains(4), "left side intact");
        check(t.contains(7) && t.contains(8) && t.contains(9), "right side intact");
        check(t.size() == 6, "size 6 after removing two-child node");
    }

    // remove a missing key
    {
        BST<int> t;
        t.insert(5); t.insert(3);
        t.remove(42);
        check(t.size() == 2, "removing a missing key changes nothing");
    }

    // remove everything
    {
        BST<int> t;
        int keys[] = {5, 3, 8, 1, 4, 7, 9};
        for (int k : keys) t.insert(k);
        for (int k : keys) t.remove(k);
        check(t.empty(), "tree is empty after removing everything");
        check(t.size() == 0, "size 0 after removing everything");
    }

    
    {
        BST<int> t;
        int keys[] = {5, 3, 8, 1, 4, 7, 9};
        for (int k : keys) t.insert(k);
        LinkedList<int> out;
        t.in_order(out);
        bool sorted = (out.size() == 7);
        int prev = out.front(); out.pop_front();
        while (!out.empty()) {
            if (out.front() <= prev) sorted = false;
            prev = out.front(); out.pop_front();
        }
        check(sorted, "in_order gives sorted keys");
    }

    return 0;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_bst.cpp -o test_bst && ./test_bst