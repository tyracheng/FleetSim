#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include "../src/map_loader.h"
#include "../src/fleet.h"

static int failures = 0;
static void check(bool ok, const std::string& name) {
    if (!ok) { std::cout << "FAIL: " << name << "\n"; failures++; }
}
static bool close_to(double a, double b) { return std::fabs(a - b) < 1e-9; }

static Order make_order(int id, Coords pickup, Coords dropoff) {
    Order o;
    o.id = id;
    o.pickup = pickup;
    o.dropoff = dropoff;
    return o;
}

int main() {
    WarehouseMap map = load_map("maps/warehouse.map");

    // nothing submitted: ticks pass, nothing happens
    {
        Fleet f(map, {Coords(1, 4)});
        check(f.now() == 0, "clock starts at 0");
        check(close_to(f.average_wait(), 0.0), "average wait is 0 when no order was taken");
        f.tick();
        f.tick();
        check(f.now() == 2, "each tick moves the clock by 1");
        check(f.completed() == 0, "no orders completed");
        check(f.waiting() == 0, "nothing waiting");
    }

    // one robot, one order: (1,4) -> pickup (4,4) -> drop-off (4,6) = 5 moves
    {
        Fleet f(map, {Coords(1, 4)});
        f.submit(make_order(1, Coords(4, 4), Coords(4, 6)));
        check(f.waiting() == 1, "submitted order waits in the queue");
        f.tick();   // the free robot takes the order
        check(f.waiting() == 0, "free robot took the order in the first tick");
        check(f.completed() == 0, "not completed yet");
        for (int i = 0; i < 4; i++) f.tick();
        check(f.completed() == 0, "still not completed after 5 ticks");
        f.tick();   // 6th tick: the 5th move
        check(f.completed() == 1, "completed after 6 ticks");
        check(close_to(f.average_wait(), 0.0), "order taken at once, so wait is 0");
    }

    // one robot, two orders at the same time: the second one has to wait
    {
        Fleet f(map, {Coords(1, 4)});
        f.submit(make_order(1, Coords(4, 4), Coords(4, 6)));
        f.submit(make_order(2, Coords(4, 6), Coords(4, 4)));
        f.tick();
        check(f.waiting() == 1, "second order waits while the robot is busy");
        for (int i = 0; i < 4; i++) f.tick();
        check(f.waiting() == 1, "second order still waits after 5 ticks");
        f.tick();   // order 1 finishes and the robot takes order 2 in the same tick
        check(f.completed() == 1, "first order completed after 6 ticks");
        check(f.waiting() == 0, "robot took the waiting order in the same tick it finished");
        check(close_to(f.average_wait(), 2.5), "average wait is (0 + 5) / 2 = 2.5");
        f.tick();
        f.tick();
        check(f.completed() == 2, "second order completed after 8 ticks");
    }

    // two robots, two orders: nobody waits
    {
        Fleet f(map, {Coords(1, 4), Coords(1, 7)});
        f.submit(make_order(1, Coords(4, 4), Coords(4, 6)));
        f.submit(make_order(2, Coords(4, 6), Coords(4, 4)));
        f.tick();
        check(f.waiting() == 0, "two free robots took both orders");
        check(close_to(f.average_wait(), 0.0), "nobody waited");
    }

    // an order submitted later waits from the tick it arrived, not from tick 0
    {
        Fleet f(map, {Coords(1, 4)});
        f.submit(make_order(1, Coords(4, 4), Coords(4, 6)));
        f.tick();                       // robot takes order 1 at tick 0
        f.tick();                       // tick 1
        f.tick();                       // tick 2
        f.submit(make_order(2, Coords(4, 6), Coords(4, 4)));   // arrives at tick 3
        for (int i = 0; i < 3; i++) f.tick();   // ticks 3, 4, 5 -> robot takes order 2 at tick 5
        check(f.waiting() == 0, "late order was taken at tick 5");
        check(close_to(f.average_wait(), 1.0), "late order waited 5 - 3 = 2, average (0 + 2) / 2 = 1");
    }

    if (failures == 0) std::cout << "ALL PASSED\n";
    return failures == 0 ? 0 : 1;
} // clang++ -std=c++17 -Wall -Wextra -g tests/test_fleet.cpp -o test_fleet && ./test_fleet