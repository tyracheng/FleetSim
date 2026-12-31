#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include "../src/map_loader.h"

static int failures = 0;
static void check(bool ok, const std::string& name) {
    if (!ok) { std::cout << "FAIL: " << name << "\n"; failures++; }
}
static void write_file(const std::string& path, const std::string& text) {
    std::ofstream out{path};
    out << text;
}
template <typename F>
static bool throws(F f) {
    try { f(); } catch (const std::exception&) { return true; }
    return false;
}

int main() {
    WarehouseMap m = load_map("maps/warehouse.map");
    check(m.width() == 13, "warehouse width is 13");
    check(m.height() == 9, "warehouse height is 9");
    check(!m.valid(0, 0), "corner is a wall");
    check(m.valid(1, 1), "dock D is open");
    check(m.valid(1, 4), "pickup station S is open");
    check(m.valid(11, 2), "charging spot C is open");
    check(m.components().size() == 1, "warehouse is one zone");

    write_file("/tmp/fleetsim_loader_ok.map", "...\n.#.\n...\n");
    WarehouseMap small = load_map("/tmp/fleetsim_loader_ok.map");
    check(small.width() == 3 && small.height() == 3, "small map is 3 by 3");
    check(!small.valid(1, 1), "small map centre is a wall");

    check(throws([] { load_map("/tmp/no_such_fleetsim_file.map"); }), "missing file throws");
    write_file("/tmp/fleetsim_loader_empty.map", "");
    check(throws([] { load_map("/tmp/fleetsim_loader_empty.map"); }), "empty file throws");
    write_file("/tmp/fleetsim_loader_uneven.map", "...\n..\n...\n");
    check(throws([] { load_map("/tmp/fleetsim_loader_uneven.map"); }), "uneven rows throw");

    std::cout << (failures == 0 ? "ALL PASSED\n" : "SOME FAILED\n");
    return failures == 0 ? 0 : 1;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_loader.cpp -o test_loader && ./test_loader