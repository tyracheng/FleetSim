#pragma once
#include <cstddef>
#include <vector>
#include "warehouse_map.h"
#include "routing.h"
#include "ds/queue.h"


struct Order {
    int id = 0;
    Coords pickup;
    Coords dropoff;
    int arrival_tick = 0;
};

constexpr int MAX_PLAN_TICKS = 200;

class Robot {
public:
    explicit Robot(Coords start) : pos_(start) {} // don't turn coords into robot 

    Coords position() const { 
        return pos_;
    }

    bool is_free() const {
        return !busy_;
    }

    // bool assign(const Order& order, const WarehouseMap& map) {
    //     order_ = order;
    //     SearchResult pathway_p = astar(map, pos_, order.pickup);
    //     SearchResult pathway_d = astar(map, order.pickup, order.dropoff);

    //     if (pathway_p.path.empty() || pathway_d.path.empty()) {
    //         return false;
    //     }

    //     path_ = pathway_p.path;
    //     path_.insert(path_.end(), pathway_d.path.begin() + 1, pathway_d.path.end());

    //     next_ = 1;
    //     busy_ = true;

    //     return true; 
    // } old astar

    bool assign(const Order& order, const WarehouseMap& map, ReservationTable& table, int start_tick) {
        table.unpark(pos_);

        SearchResult to_pickup = SpaceTimeAStar(map, pos_, order.pickup, table, start_tick, MAX_PLAN_TICKS, false);
        if (to_pickup.path.empty()) {
            table.park(pos_, start_tick);
            return false;
        }
        int pickup_tick = start_tick + static_cast<int>(to_pickup.path.size()) - 1;

        SearchResult to_dropoff = SpaceTimeAStar(map, order.pickup, order.dropoff, table, pickup_tick, MAX_PLAN_TICKS, true);
        if (to_dropoff.path.empty()) {
            table.park(pos_, start_tick);
            return false;
        }

        order_ = order;
        path_ = to_pickup.path;
        path_.insert(path_.end(), to_dropoff.path.begin() + 1, to_dropoff.path.end());

        for (std::size_t i = 0; i < path_.size(); i++) {
            int tick = start_tick + static_cast<int>(i);
            table.reserve(path_[i], tick);
            if (i + 1 < path_.size() && !(path_[i] == path_[i + 1])) {
                table.reserve_move(path_[i], path_[i + 1], tick);
            }
        }
        table.park(path_.back(), start_tick + static_cast<int>(path_.size()) - 1);

        next_ = 1;
        busy_ = true;
        return true;
    }

    bool step() {
        if (is_free()) {
            return false;
        }

        pos_ = path_[next_];
        next_++;

        if (next_ == path_.size()) {
            busy_ = false;
            return true;
        } else {
            return false; 
        }
    }


private:
    Coords pos_; // where robot is right now
    Order order_; // the order it is working on
    bool busy_ = false; // true while it is working on an order
    std::vector<Coords> path_; // current location -> pickup -> dropoff
    std::size_t next_ = 0; // index in path_ of the location to move to next

};

// all the robots and the orders waiting for the robots. the warehouse
class Fleet {
public:
    Fleet(const WarehouseMap& map, const std::vector<Coords>& starts): map_(map), table_(map.width(), map.height()) {
        for (Coords start: starts) {
            robots_.push_back(Robot(start));
            table_.park(start, 0);
        }
    }

    int now() const {
        return now_;
    }

    int completed() const {
        return completed_;
    }

    std::size_t waiting() const {
        return waiting_.size();
    }

    int collisions() const {
        return collisions_;
    }

    std::vector<Coords> robot_positions() const {
        std::vector<Coords> ret;
        for (const Robot& r: robots_) {
            ret.push_back(r.position());
        }

        return ret; 
    }

    void submit(Order order) {
        if (order.pickup == order.dropoff) {
            return;
        }
        order.arrival_tick = now_;
        waiting_.enqueue(order);
    }

    void tick() { // like a clock 
        std::vector<Coords> before;  

        for (Robot& r: robots_) {
            before.push_back(r.position());
        }

        for (Robot& r: robots_) {
            if (r.step()) {
                completed_++;
            }
        }

        for (size_t i = 0; i < robots_.size(); i++) {
            for (size_t j = i + 1; j < robots_.size(); j++) {
                if (robots_[i].position() == robots_[j].position() || (robots_[i].position() == before[j] && robots_[j].position() == before[i])) { // "odd" case and "even" case
                    collisions_++;
                }

            }
        }

        for (Robot& r: robots_) {
            if (!waiting_.empty() && r.is_free()) {
                Order front_ = waiting_.front();
                if (r.assign(front_, map_, table_, now_ + 1)) {
                    waiting_.dequeue();
                    total_wait += now_ - front_.arrival_tick;
                    started_++;
                }
            }
        }

        now_++;
    }

    double average_wait() const {
        if (started_ == 0) {
            return 0.0;
        } else {
            return static_cast<double>(total_wait) / started_;
        }
    };



private:
    WarehouseMap map_;
    std::vector<Robot> robots_;
    Queue<Order> waiting_;
    int now_ = 0; // current tick number
    int completed_ = 0; // orders finished so far
    int started_ = 0; // orders a robot has taken so far
    int total_wait = 0; // sum of (tick a robot took the order - tick the order arrived)
    int collisions_ = 0;

    ReservationTable table_;

};