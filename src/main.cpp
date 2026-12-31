#include <iostream>
#include <exception>
#include <random>
#include <vector>
#include <thread>
#include <chrono>

#include "warehouse_map.h"
#include "map_loader.h"
#include "fleet.h"

Coords random_open_location(const WarehouseMap& map, std::mt19937& rng) {
    std::uniform_int_distribution<int> dice_x(0, map.width() - 1);
    std::uniform_int_distribution<int> dice_y(0, map.height() - 1);

    int rand_x = dice_x(rng);
    int rand_y = dice_y(rng);

    while (!map.valid(rand_x, rand_y)) {
        rand_x = dice_x(rng);
        rand_y = dice_y(rng);
    }

    return Coords(rand_x, rand_y);
}

void draw(const WarehouseMap& map, const std::vector<Coords>& robots, int tick) {
    std::cout << "\033[H\033[2J"; // clear the screen so each tick redraws in place. moves the cursor back to the top left.
    for (int y = 0; y < map.height(); y++) {
        for (int x = 0; x < map.width(); x++) {
            bool has_robot = false; 
            for (const Coords& r: robots) {
                if (r == Coords(x, y)) {
                    has_robot = true;
                } 
            }

            if (has_robot) {
                std::cout << "R";
            } else if (map.valid(x, y)) {
                std::cout << "."; 
            } else {
                std::cout << "#";
            }
                
            
        }
        std::cout << "\n";
    }
    std::cout << "tick: " << tick << "\n";

}


int main() {
    const int TOTALTICKS = 120;
    const double ORDERCHANCE = 0.2; // how likely an order arrives at any given tick, 20%
    const bool DRAW = true; 
    std::mt19937 rng(0); // play around

    try {
        WarehouseMap map = load_map("maps/warehouse.map");
        std::vector<Coords> starts ={Coords(1, 1), Coords(1, 4), Coords(1, 7)}; // see map for reference
        Fleet fleet(map, starts);
        int next_id = 1; 

        for (int i = 0; i < TOTALTICKS; i++) {
            std::uniform_real_distribution<double> dice(0, 1);
            if (dice(rng) < ORDERCHANCE) {
                Order order;
                order.id = next_id; 
                next_id++;
                order.pickup = random_open_location(map, rng);
                do {
                    order.dropoff = random_open_location(map, rng);
                } while (order.dropoff == order.pickup);
                fleet.submit(order); 
            }

            fleet.tick();

            if (DRAW) {
                draw(map, fleet.robot_positions(), fleet.now());
                std::this_thread::sleep_for(std::chrono::milliseconds(100)); // pause the program for 0.1 second after each frame
            }
        }

        std::cout << "ticks run: " << fleet.now() << "\n";
        std::cout << "orders completed: " << fleet.completed() << "\n";
        std::cout << "orders still waiting: " << fleet.waiting() << "\n";
        std::cout << "average wait: " << fleet.average_wait() << "\n";
        std::cout << "collisions: " << fleet.collisions() << "\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}

// clang++ -std=c++17 -Wall -Wextra -g src/main.cpp -o fleetsim && ./fleetsim