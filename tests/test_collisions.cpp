#include <iostream>
#include <string>
#include <random>
#include <vector>
#include "../src/map_loader.h"
#include "../src/fleet.h"

static int failures = 0;
static void check(bool ok, const std::string& name) {
    if (!ok) { std::cout << "FAIL: " << name << "\n"; failures++; }
}

static Order make_order(int id, Coords pickup, Coords dropoff) {
    Order o;
    o.id = id;
    o.pickup = pickup;
    o.dropoff = dropoff;
    return o;
}

int main() {
    WarehouseMap map = load_map("maps/warehouse.map");

    // no robot ever meets another: the count stays 0
    {
        Fleet f(map, {Coords(1, 1), Coords(1, 7)});
        f.submit(make_order(1, Coords(1, 1), Coords(9, 1)));   // along the top corridor
        f.submit(make_order(2, Coords(1, 7), Coords(9, 7)));   // along the bottom corridor
        for (int i = 0; i < 30; i++) f.tick();
        check(f.completed() == 2, "both orders finished");
        check(f.collisions() == 0, "robots in different corridors never collide");
    }

    // no orders at all: nothing moves, nothing collides
    {
        Fleet f(map, {Coords(1, 4), Coords(1, 7)});
        for (int i = 0; i < 10; i++) f.tick();
        check(f.collisions() == 0, "idle robots on different locations do not collide");
    }

    // two robots drive toward each other along y = 4: (1,4) -> (10,4) and (11,4) -> (2,4)
    {
        Fleet f(map, {Coords(1, 4), Coords(11, 4)});
        f.submit(make_order(1, Coords(1, 4), Coords(10, 4)));
        f.submit(make_order(2, Coords(11, 4), Coords(2, 4)));
        for (int i = 0; i < 60; i++) f.tick();
        check(f.completed() == 2, "head-on: both orders finished");
        check(f.collisions() == 0, "head-on: robots avoid each other");
    }

    // two robots next to each other want to go through each other along y = 4
    {
        Fleet f(map, {Coords(5, 4), Coords(6, 4)});
        f.submit(make_order(1, Coords(5, 4), Coords(8, 4)));
        f.submit(make_order(2, Coords(6, 4), Coords(3, 4)));
        for (int i = 0; i < 60; i++) f.tick();
        check(f.completed() == 2, "swap: both orders finished");
        check(f.collisions() == 0, "swap: robots do not swap through each other");
    }

    // a robot drives through a parked robot's location: counted once
    {
        Fleet f(map, {Coords(1, 4), Coords(6, 4)});
        f.submit(make_order(1, Coords(1, 4), Coords(11, 4)));
        for (int i = 0; i < 20; i++) f.tick();
        check(f.completed() == 1, "pass-through: the order finished");
        check(f.collisions() == 0, "pass-through: goes around the parked robot");
    }

    // a long random run with several robots: still no collisions
    {
        std::mt19937 rng(0);
        std::uniform_int_distribution<int> dice_x(0, map.width() - 1);
        std::uniform_int_distribution<int> dice_y(0, map.height() - 1);
        std::uniform_real_distribution<double> chance(0.0, 1.0);
        Fleet f(map, {Coords(1, 1), Coords(1, 4), Coords(1, 7), Coords(11, 2), Coords(11, 6)});
        int next_id = 1;
        for (int t = 0; t < 300; t++) {
            if (chance(rng) < 0.3) {
                Coords pickup, dropoff;
                do { pickup = Coords(dice_x(rng), dice_y(rng)); } while (!map.valid(pickup.x, pickup.y));
                do { dropoff = Coords(dice_x(rng), dice_y(rng)); } while (!map.valid(dropoff.x, dropoff.y) || dropoff == pickup);
                f.submit(make_order(next_id++, pickup, dropoff));
            }
            f.tick();
        }
        check(f.completed() > 10, "random run: orders get done");
        check(f.collisions() == 0, "random run: no collisions");
    }

    if (failures == 0) std::cout << "ALL PASSED\n";
    return failures == 0 ? 0 : 1;
}

// clang++ -std=c++17 -Wall -Wextra tests/test_collisions.cpp -o test_collisions && ./test_collisions