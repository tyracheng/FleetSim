#include <iostream>
#include <string>
#include "../src/map_loader.h"
#include "../src/routing.h"

static int failures = 0;
static void check(bool ok, const std::string& name) {
    if (!ok) { std::cout << "FAIL: " << name << "\n"; failures++; }
}

int main() {
    WarehouseMap map = load_map("maps/warehouse.map");

    // an empty table: same length as the plain astar
    {
        ReservationTable table(map.width(), map.height());
        Coords a(1, 4), b(9, 7);
        SearchResult plain = astar(map, a, b);
        SearchResult timed = SpaceTimeAStar(map, a, b, table, 0, 200, false);
        check(!timed.path.empty(), "empty table: a route is found");
        check(timed.path.size() == plain.path.size(), "empty table: same length as astar");
        check(timed.path.front() == a && timed.path.back() == b, "empty table: starts and ends right");
    }

    // start equals goal: a one-entry route
    {
        ReservationTable table(map.width(), map.height());
        SearchResult r = SpaceTimeAStar(map, Coords(4, 4), Coords(4, 4), table, 0, 200, false);
        check(r.path.size() == 1, "start == goal: one entry");
    }

    // a reserved location on the straight route at the right tick forces a wait or detour
    {
        ReservationTable table(map.width(), map.height());
        table.reserve(Coords(3, 4), 2);   // (1,4) -> (2,4) at tick 1 -> (3,4) at tick 2 would hit it
        SearchResult r = SpaceTimeAStar(map, Coords(1, 4), Coords(5, 4), table, 0, 200, false);
        check(!r.path.empty(), "reserved location: a route is still found");
        check(r.path.size() > 5, "reserved location: route takes longer than 4 moves");
        bool hit = false;
        for (size_t i = 0; i < r.path.size(); i++) {
            if (r.path[i] == Coords(3, 4) && i == 2) hit = true;
        }
        check(!hit, "reserved location: route is not at (3,4) at tick 2");
    }

    // a blocked move (the opposite move is already taken) cannot be used
    {
        ReservationTable table(map.width(), map.height());
        table.reserve_move(Coords(3, 4), Coords(2, 4), 1);   // someone moves (3,4)->(2,4) at tick 1
        SearchResult r = SpaceTimeAStar(map, Coords(2, 4), Coords(3, 4), table, 1, 200, false);
        check(!r.path.empty(), "blocked swap: a route is found");
        check(!(r.path.size() >= 2 && r.path[0] == Coords(2, 4) && r.path[1] == Coords(3, 4)),
              "blocked swap: does not step straight through the other robot");
    }

    // a goal that is parked on forever is unreachable: empty route
    {
        ReservationTable table(map.width(), map.height());
        table.park(Coords(5, 4), 0);
        SearchResult r = SpaceTimeAStar(map, Coords(1, 4), Coords(5, 4), table, 0, 50, false);
        check(r.path.empty(), "parked goal: no route");
    }

    // keep_goal_clear refuses a goal that gets reserved later
    {
        ReservationTable table(map.width(), map.height());
        for (int t = 6; t <= 60; t++) table.reserve(Coords(5, 4), t);   // goal taken from tick 6 on
        SearchResult r = SpaceTimeAStar(map, Coords(1, 4), Coords(5, 4), table, 0, 50, true);
        check(r.path.empty(), "keep_goal_clear: goal reserved soon after arrival means no route");
        SearchResult r2 = SpaceTimeAStar(map, Coords(1, 4), Coords(5, 4), table, 0, 50, false);
        check(!r2.path.empty(), "without keep_goal_clear the same goal is fine");
    }

    if (failures == 0) std::cout << "ALL PASSED\n";
    return failures == 0 ? 0 : 1;
}