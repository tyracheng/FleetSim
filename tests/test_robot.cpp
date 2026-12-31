#include <iostream>
#include <string>
#include "../src/map_loader.h"
#include "../src/fleet.h"

static int failures = 0;
static void check(bool ok, const std::string& name) {
    if (!ok) { std::cout << "FAIL: " << name << "\n"; failures++; }
}
static int dist(Coords a, Coords b) {
    return (a.x > b.x ? a.x - b.x : b.x - a.x) + (a.y > b.y ? a.y - b.y : b.y - a.y);
}

int main() {
    WarehouseMap map = load_map("maps/warehouse.map");

    // a new robot is free and stands where we put it
    ReservationTable table(map.width(), map.height());
    Robot r(Coords(1, 4));
    check(r.is_free(), "new robot is free");
    check(r.position() == Coords(1, 4), "new robot is at its start");

    // stepping a free robot does nothing
    check(r.step() == false, "step on a free robot returns false");
    check(r.position() == Coords(1, 4), "step on a free robot does not move it");

    // order: pickup (4,4), drop-off (4,6). Robot at (1,4).
    // 3 moves to the pickup + 2 moves to the drop-off = 5 steps.
    Order o;
    o.id = 1;
    o.pickup = Coords(4, 4);
    o.dropoff = Coords(4, 6);
    o.arrival_tick = 0;
    r.assign(o, map, table, 1);
    check(!r.is_free(), "robot is busy after assign");
    check(r.position() == Coords(1, 4), "assign does not move the robot yet");

    bool moved_one_at_a_time = true;
    bool stays_on_open_locations = true;
    for (int i = 1; i <= 4; i++) {
        Coords before = r.position();
        bool done = r.step();
        if (done) check(false, "robot finished too early at step " + std::to_string(i));
        if (dist(before, r.position()) != 1) moved_one_at_a_time = false;
        if (!map.valid(r.position().x, r.position().y)) stays_on_open_locations = false;
        if (i == 3) check(r.position() == Coords(4, 4), "robot is at the pickup after 3 steps");
    }
    check(!r.is_free(), "robot is still busy after 4 steps");

    Coords before = r.position();
    bool done = r.step();
    if (dist(before, r.position()) != 1) moved_one_at_a_time = false;
    check(done, "step 5 returns true (order finished)");
    check(r.is_free(), "robot is free after the drop-off");
    check(r.position() == Coords(4, 6), "robot ends at the drop-off");
    check(moved_one_at_a_time, "every step moves exactly one location");
    check(stays_on_open_locations, "robot never stands in a wall");

    // the robot can take another order right away
    Order o2;
    o2.id = 2;
    o2.pickup = Coords(4, 6);     // already standing on the pickup
    o2.dropoff = Coords(4, 4);
    r.assign(o2, map, table, 100);
    check(!r.is_free(), "robot is busy again");
    check(r.step() == false, "second order: step 1 not finished");
    check(r.step() == true, "second order: finished after 2 steps");
    check(r.position() == Coords(4, 4), "second order ends at (4,4)");

    if (failures == 0) std::cout << "ALL PASSED\n";
    return failures == 0 ? 0 : 1;
} // clang++ -std=c++17 -Wall -Wextra tests/test_robot.cpp -o test_robot && ./test_robot