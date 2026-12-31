#pragma once
#include "warehouse_map.h"
#include "ds/hash_table.h"
// reference paper: https://cdn.aaai.org/AIIDE/2005/AIIDE05-020.pdf 
//     cooperative A* 
// here, value in hashtable is always true because we only care about whether location is in table 

class ReservationTable {
    public:
        ReservationTable(int width, int height) : cells_(width * height), width_(width) {}
        // location table key: tick * cells_ + location number 
        // move table key: (t * cells_ + from number) * cells_ + to number
        
        void reserve(Coords location, int tick) {
            locations_.put(location_key(location, tick), true); 
        }

        bool is_free(Coords location, int tick) const {
            int parked_from = 0;
            if (parked_.get(number(location), parked_from) && tick >= parked_from) {
                return false;
            }
            return !locations_.contains(location_key(location, tick));
        }

        void reserve_move(Coords from, Coords to, int tick) {
            moves_.put(move_key(to, from, tick), true);
        }

        void park(Coords location, int from_tick) {
            parked_.put(number(location), from_tick);
        }

        void unpark(Coords location) {
            parked_.remove(number(location));
        }

        bool blocked (Coords from, Coords to, int tick) const {
            return moves_.contains(move_key(from, to, tick));
        }

        HashTable<bool> locations_; // location records: (location, tick) true if taken

        int location_key(Coords c, int tick) const {
            return tick * cells_ + number(c);
        }

    private:
        int cells_; // number of locations on the map
        int width_; // map width to turn (x,y) into one location number. determines when the next row begins 
        HashTable<bool> moves_; // move records: this move is blocked at this tick
        HashTable<int> parked_; // remembers which locations have a robot sitting on them and since when.
        int number(Coords c) const { // location number = y * width + x
            return c.y * width_ + c.x;
        }

        int move_key(Coords from, Coords to, int tick) const {
            return (tick * cells_ + number(from)) * cells_ + number(to);
        }
};
