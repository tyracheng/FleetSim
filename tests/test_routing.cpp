#include <iostream>
#include <string>
#include <vector>
#include "../src/routing.h"

static int failures = 0;
static void check(bool ok, const char* name) {
    if (ok) { std::cout << "PASS: " << name << "\n"; }
    else { std::cout << "FAIL: " << name << "\n"; failures++; }
}

// true if path starts at start, ends at goal, and every step is one move between open locations
static bool path_ok(const WarehouseMap& m, const std::vector<Coords>& p, Coords start, Coords goal) {
    if (p.empty()) return false;
    if (!(p.front() == start) || !(p.back() == goal)) return false;
    for (size_t i = 0; i + 1 < p.size(); i++) {
        if (!m.edge(p[i], p[i + 1])) return false;
    }
    return true;
}

static bool no_repeats(const std::vector<Coords>& p) {
    for (size_t i = 0; i < p.size(); i++)
        for (size_t j = i + 1; j < p.size(); j++)
            if (p[i] == p[j]) return false;
    return true;
}

int main() {
    // open room, 4 wide and 3 tall
    std::vector<std::string> open = { "....", "....", "...." };
    WarehouseMap mo(open);
    std::vector<Coords> p1 = shortest_path(mo, Coords(0, 0), Coords(3, 2));
    check(p1.size() == 6, "open room: path from (0,0) to (3,2) has 6 locations");
    check(path_ok(mo, p1, Coords(0, 0), Coords(3, 2)), "open room: path starts, ends and steps correctly");
    check(no_repeats(p1), "open room: no location appears twice");

    // a wall forces a detour
    std::vector<std::string> detour = { "..#.", "..#.", "...." };
    WarehouseMap md(detour);
    std::vector<Coords> p2 = shortest_path(md, Coords(0, 0), Coords(3, 0));
    check(p2.size() == 8, "detour: must go around the wall, 8 locations");
    check(path_ok(md, p2, Coords(0, 0), Coords(3, 0)), "detour: path steps correctly");

    // picks the shorter of two routes
    std::vector<std::string> two = { "....", ".##.", "...." };
    WarehouseMap mt(two);
    std::vector<Coords> p3 = shortest_path(mt, Coords(0, 0), Coords(3, 0));
    check(p3.size() == 4, "two routes: takes the short one along the top (4 locations)");

    // start equals goal
    std::vector<Coords> p4 = shortest_path(mo, Coords(2, 1), Coords(2, 1));
    check(p4.size() == 1 && p4[0] == Coords(2, 1), "start equals goal: path is just that location");

    // no route exists
    std::vector<std::string> split = { "..#.", "..#.", "..#." };
    WarehouseMap ms(split);
    check(shortest_path(ms, Coords(0, 0), Coords(3, 0)).empty(), "different zones: empty path");

    // bad start or goal
    check(shortest_path(md, Coords(0, 0), Coords(2, 0)).empty(), "goal is a wall: empty path");
    check(shortest_path(md, Coords(2, 0), Coords(0, 0)).empty(), "start is a wall: empty path");
    check(shortest_path(mo, Coords(0, 0), Coords(9, 9)).empty(), "goal outside the map: empty path");

    // the real warehouse
    std::vector<std::string> w = {
        "#############",
        "#D..........#",
        "#.##.##.##.C#",
        "#.##.##.##..#",
        "#S..........#",
        "#.##.##.##..#",
        "#.##.##.##.C#",
        "#D..........#",
        "#############" };
    WarehouseMap mw(w);
    std::vector<Coords> p5 = shortest_path(mw, Coords(1, 4), Coords(1, 1));
    check(p5.size() == 4 && path_ok(mw, p5, Coords(1, 4), Coords(1, 1)), "warehouse: pickup station to upper dock, 4 locations");
    std::vector<Coords> p6 = shortest_path(mw, Coords(1, 4), Coords(11, 6));
    check(p6.size() == 13 && path_ok(mw, p6, Coords(1, 4), Coords(11, 6)), "warehouse: pickup station to lower charging spot, 13 locations");

    // a big map must not be slow
    std::vector<std::string> big(200, std::string(200, '.'));
    WarehouseMap mb(big);
    std::vector<Coords> p7 = shortest_path(mb, Coords(0, 0), Coords(199, 199));
    check(p7.size() == 399 && path_ok(mb, p7, Coords(0, 0), Coords(199, 199)), "200x200 room: path of 399 locations");

    // ---------- A* ----------
    // the guess
    check(guess(Coords(0, 0), Coords(3, 2)) == 5, "guess: (0,0) to (3,2) is 5 steps if there were no walls");
    check(guess(Coords(4, 1), Coords(1, 5)) == 7, "guess: works when the goal is up and to the left");
    check(guess(Coords(2, 2), Coords(2, 2)) == 0, "guess: same location is 0");

    // paths on the maps above
    SearchResult a1 = astar(mo, Coords(0, 0), Coords(3, 2));
    check(a1.path.size() == 6 && path_ok(mo, a1.path, Coords(0, 0), Coords(3, 2)), "A* open room: path of 6 locations");
    SearchResult a2 = astar(md, Coords(0, 0), Coords(3, 0));
    check(a2.path.size() == 8 && path_ok(md, a2.path, Coords(0, 0), Coords(3, 0)), "A* detour: 8 locations");
    check(astar(mt, Coords(0, 0), Coords(3, 0)).path.size() == 4, "A* two routes: takes the short one (4 locations)");

    // special cases
    SearchResult a3 = astar(mo, Coords(2, 1), Coords(2, 1));
    check(a3.path.size() == 1 && a3.path[0] == Coords(2, 1), "A* start equals goal: just that location");
    check(astar(ms, Coords(0, 0), Coords(3, 0)).path.empty(), "A* different zones: empty path");
    check(astar(md, Coords(0, 0), Coords(2, 0)).path.empty(), "A* goal is a wall: empty path");
    check(astar(md, Coords(2, 0), Coords(0, 0)).path.empty(), "A* start is a wall: empty path");
    check(astar(mo, Coords(0, 0), Coords(9, 9)).path.empty(), "A* goal outside the map: empty path");

    // the warehouse
    SearchResult a4 = astar(mw, Coords(1, 4), Coords(11, 6));
    check(a4.path.size() == 13 && path_ok(mw, a4.path, Coords(1, 4), Coords(11, 6)), "A* warehouse: pickup station to charging spot, 13 locations");

    // A* must agree with your BFS on the length of the shortest path
    check(astar(mw, Coords(1, 1), Coords(11, 7)).path.size() == shortest_path(mw, Coords(1, 1), Coords(11, 7)).size(), "A* matches BFS: dock to far dock corner");
    check(astar(mw, Coords(1, 4), Coords(1, 7)).path.size() == shortest_path(mw, Coords(1, 4), Coords(1, 7)).size(), "A* matches BFS: station to lower dock");

    // guess off means Dijkstra: same answer, more work
    SearchResult a_off = astar(mw, Coords(1, 4), Coords(11, 6), false);
    check(a_off.path.size() == 13, "A* with the guess off: still finds a 13 location path");
    check(a4.expanded > 0 && a4.expanded < a_off.expanded, "A* warehouse: examines fewer locations than with the guess off");

    // big room
    SearchResult big_on = astar(mb, Coords(0, 0), Coords(199, 199), true);
    SearchResult big_off = astar(mb, Coords(0, 0), Coords(199, 199), false);
    check(big_on.path.size() == 399 && big_off.path.size() == 399, "A* 200x200 room: both find a 399 location path");
    check(big_on.expanded <= big_off.expanded, "A* 200x200 room: never examines more locations than with the guess off");

    std::cout << "A* examined " << a4.expanded << " locations, guess off examined " << a_off.expanded << " (warehouse)\n";

    std::cout << (failures == 0 ? "ALL PASSED\n" : "SOME FAILED\n");
    return failures == 0 ? 0 : 1;
}

// clang++ -std=c++17 -Wall -Wextra -g tests/test_routing.cpp -o test_routing && ./test_routing