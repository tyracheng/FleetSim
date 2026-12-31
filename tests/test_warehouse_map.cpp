#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include "../src/warehouse_map.h"

static int failures = 0;
static void check(bool ok, const char* name) {
    if (ok) { std::cout << "PASS: " << name << "\n"; }
    else { std::cout << "FAIL: " << name << "\n"; failures++; }
}

static bool has(const std::vector<Coords>& v, int x, int y) {
    for (size_t i = 0; i < v.size(); i++) if (v[i].x == x && v[i].y == y) return true;
    return false;
}

static std::vector<int> zone_sizes(const WarehouseMap& m) {
    std::vector<std::vector<Coords>> zones = m.components();
    std::vector<int> sizes;
    for (size_t i = 0; i < zones.size(); i++) sizes.push_back((int)zones[i].size());
    std::sort(sizes.begin(), sizes.end());
    return sizes;
}

int main() {
    std::vector<std::string> a = { "..#.", ".##.", "...." };
    WarehouseMap m(a);

    std::cout << "--- valid ---\n";
    check(m.valid(0, 0) == true, "open floor is valid");
    check(m.valid(2, 0) == false, "wall is not valid");
    check(m.valid(-1, 0) == false, "x below 0 is not valid");
    check(m.valid(0, 3) == false, "y past the last row is not valid");
    check(m.valid(4, 0) == false, "x past the last column is not valid");

    std::cout << "--- edge ---\n";
    check(m.edge(Coords(0, 0), Coords(1, 0)) == true, "side by side open floor is an aisle");
    check(m.edge(Coords(0, 0), Coords(0, 1)) == true, "above and below open floor is an aisle");
    check(m.edge(Coords(0, 1), Coords(0, 0)) == true, "edge works in both directions");
    check(m.edge(Coords(1, 0), Coords(2, 0)) == false, "no aisle into a wall");
    check(m.edge(Coords(0, 0), Coords(1, 1)) == false, "diagonal is not an aisle");
    check(m.edge(Coords(0, 0), Coords(0, 0)) == false, "a location has no aisle to itself");
    check(m.edge(Coords(0, 0), Coords(2, 2)) == false, "far apart locations are not joined");
    check(m.edge(Coords(0, 2), Coords(-1, 2)) == false, "no aisle off the map");

    std::cout << "--- neighbours ---\n";
    std::vector<Coords> n00 = m.neighbours(0, 0);
    check(n00.size() == 2 && has(n00, 1, 0) && has(n00, 0, 1), "corner (0,0) has 2 neighbours");
    std::vector<Coords> n10 = m.neighbours(1, 0);
    check(n10.size() == 1 && has(n10, 0, 0), "(1,0) has 1 neighbor, wall on its right and below");
    std::vector<Coords> n22 = m.neighbours(2, 2);
    check(n22.size() == 2 && has(n22, 1, 2) && has(n22, 3, 2), "(2,2) has 2 neighbours");
    std::vector<Coords> n31 = m.neighbours(3, 1);
    check(n31.size() == 2 && has(n31, 3, 0) && has(n31, 3, 2), "(3,1) has 2 neighbours");
    check(m.neighbours(1, 1).size() == 0, "a wall has no neighbours");

    std::cout << "--- components ---\n";
    std::vector<int> s1 = zone_sizes(m);
    check(s1.size() == 1 && s1[0] == 9, "winding floor plan is one zone of 9");

    std::vector<std::string> b = { "..#.", "..#.", "..#." };
    WarehouseMap m2(b);
    std::vector<int> s2 = zone_sizes(m2);
    check(s2.size() == 2 && s2[0] == 3 && s2[1] == 6, "a wall splits the floor into zones of 3 and 6");

    std::vector<std::string> c = { "#.", ".#" };
    WarehouseMap m3(c);
    std::vector<int> s3 = zone_sizes(m3);
    check(s3.size() == 2 && s3[0] == 1 && s3[1] == 1, "diagonal locations are two separate zones");

    std::vector<std::string> d = { "###", "###" };
    WarehouseMap m4(d);
    check(m4.components().size() == 0, "all walls means no zones");

    std::vector<std::string> big(200, std::string(200, '.'));
    WarehouseMap m5(big);
    std::vector<int> s5 = zone_sizes(m5);
    check(s5.size() == 1 && s5[0] == 40000, "200 by 200 open floor is one zone of 40000");

    std::vector<std::vector<Coords>> zones = m.components();
    bool noRepeat = true;
    if (zones.size() == 1) {
        for (size_t i = 0; i < zones[0].size(); i++)
            for (size_t j = i + 1; j < zones[0].size(); j++)
                if (zones[0][i] == zones[0][j]) noRepeat = false;
    }
    check(noRepeat, "no location is listed twice in a zone");

    std::cout << (failures == 0 ? "ALL PASSED\n" : "SOME FAILED\n");
    return failures;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_warehouse_map.cpp -o test_map && ./test_map