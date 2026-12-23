#pragma once
#include <string>
#include <vector>
#include "ds/queue.h"

struct Coords {
    int x;
    int y;
    Coords() : x(0), y(0) {}
    Coords(int x, int y): x(x), y(y) {}
    bool operator == (const Coords& o) const {
        return x == o.x && y == o.y;
    }

};

class WarehouseMap {
public:
    WarehouseMap(const std::vector<std::string>& rows): rows_(rows) {

        int height() const {
            return (int)rows_.size();
        }

        int width() const {
            return rows_.empty() ? 0 : (int)rows_[0].size();
        }

        bool within_bounds() {
            return 0 <= x && x <= width() && 0 <= y && y <= height();
        }

        // can a robot stand at (x, y)? 
        bool valid(int x, int y) const {
            return false;
        }


    }

private:
    std::vector<std::string> rows_;

};