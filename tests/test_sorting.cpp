#include <iostream>
#include "../src/ds/sorting.h"

void check(bool ok, const char* name, const char* what) {
    std::cout << (ok ? "PASS" : "FAIL") << ": " << name << " " << what << "\n";
} // easier formatting

void test_sort(const char* name, void (*sort_fn)(int*, int)) {
    int none[1] = {0};
    sort_fn(none, 0);
    check(check_sorted(none, 0), name, "empty");

    int one[] = {5};
    sort_fn(one, 1);
    check(check_sorted(one, 1), name, "one item");

    int sorted[] = {1, 2, 3, 4, 5};
    sort_fn(sorted, 5);
    check(check_sorted(sorted, 5), name, "already sorted");

    int reversed[] = {5, 4, 3, 2, 1};
    sort_fn(reversed, 5);
    check(check_sorted(reversed, 5), name, "reversed");

    int dups[] = {3, 1, 3, 2, 2, 1};
    sort_fn(dups, 6);
    check(check_sorted(dups, 6), name, "duplicates");

    int mixed[] = {42, 7, 19, 3, 88, 1, 56, 23, 7, 64};
    sort_fn(mixed, 10);
    check(check_sorted(mixed, 10), name, "mixed");

}

int main() {
    int a[] = {1, 2, 3};
    int b[] = {3, 2, 1};

    check(check_sorted(a, 3), "check_sorted", "sorted array");
    check(!check_sorted(b, 3), "check_sorted", "unsorted array");
    check(check_sorted(a, 0), "check_sorted", "empty array");
    check(check_sorted(a, 1), "check_sorted", "one item");

    test_sort("insertion_sort", insertion_sort<int>);
    test_sort("selection_sort", selection_sort<int>);
    test_sort("merge_sort", merge_sort<int>);
    test_sort("quick_sort", quick_sort<int>);
    return 0;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_sorting.cpp -o test_sorting && ./test_sorting