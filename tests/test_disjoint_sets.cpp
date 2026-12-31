#include <iostream>
#include "../src/ds/disjoint_sets.h"

static int passed = 0;
static int failed = 0;

void check(bool ok, const char* name) {
    if (ok) { passed++; std::cout << "PASS: " << name << "\n"; }
    else    { failed++; std::cout << "FAIL: " << name << "\n"; }
}

int main() {
    {
        DisjointSets d;
        d.addelements(5);
        check(d.num_elements() == 5, "5 elements");
        bool ok = true;
        for (int i = 0; i < 5; i++) if (d.find(i) != i || d.size(i) != 1) ok = false;
        check(ok, "each element is its own root with size 1");
    }
    {
        DisjointSets d;
        d.addelements(5);
        d.setunion(0, 1);
        check(d.find(0) == d.find(1), "0 and 1 same set");
        check(d.size(0) == 2 && d.size(1) == 2, "set of 0 and 1 has size 2");
        check(d.find(1) == 0, "tie: second argument's tree points at the first");
        check(d.find(4) == 4 && d.size(4) == 1, "4 untouched");
        check(!d.same_set(0, 4), "0 and 4 differ");
    }
    {
        DisjointSets d;
        d.addelements(6);
        d.setunion(0, 1);
        d.setunion(2, 3);
        d.setunion(1, 3);   // not roots; sets of size 2 and 2 tie
        check(d.same_set(0, 3), "merged through non-root arguments");
        check(d.size(2) == 4, "size 4 after merging two pairs");
        check(d.find(3) == 0, "tie again: root of first argument's set wins");
        d.setunion(4, 0);   // set of size 1 with set of size 4
        check(d.find(4) == 0, "smaller set points at larger set");
        check(d.size(4) == 5, "size 5 after merging a single element");
        d.setunion(1, 3);   // already together
        check(d.size(0) == 5, "union within the same set changes nothing");
        check(d.find(5) == 5 && d.size(5) == 1, "element 5 still alone");
    }
    {
        DisjointSets d;
        d.addelements(3);
        d.setunion(0, 2);
        d.addelements(2000);   // forces several capacity increases
        check(d.num_elements() == 2003, "2003 elements after growth");
        check(d.same_set(0, 2), "old unions survive growth");
        check(d.find(2002) == 2002 && d.size(2002) == 1, "late element is its own root");
    }
    {
        DisjointSets d;
        d.addelements(1000);
        for (int i = 0; i < 999; i++) d.setunion(i, i + 1);
        bool ok = true;
        for (int i = 0; i < 1000; i++) if (!d.same_set(0, i)) ok = false;
        check(ok, "chain of 1000 unions makes one set");
        check(d.size(500) == 1000, "set size is 1000");
        int r = d.find(999);
        check(d.find(999) == r && d.find(0) == r, "find is stable");
    }

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
} // clang++ -std=c++17 -Wall -Wextra -g tests/test_disjoint_sets.cpp -o test_dsets && ./test_dsets