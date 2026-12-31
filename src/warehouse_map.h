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
    WarehouseMap(const std::vector<std::string>& rows): rows_(rows) {}

    int height() const {
        return (int)rows_.size();
    }

    int width() const {
        return rows_.empty() ? 0 : (int)rows_[0].size();
    }

    bool within_bounds(int x, int y) const {
        return 0 <= x && x < width() && 0 <= y && y < height();
    }

    // can a robot stand at (x, y)?
    bool valid(int x, int y) const {
        if (!within_bounds(x, y)) {
            return false;
        }

        if (rows_[y][x] == '#') {
            return false;
        } else if (rows_[y][x] == 'T') {
            return false;
        }

        return true;
    }

    // is there an aisle between a and b?
    bool edge(Coords a, Coords b) const {
        if (!valid(a.x, a.y) || !valid(b.x, b.y)) {
            return false;
        }
        // else if (a == b) {
        //     return false;
        // }

        if (a.x + 1 == b.x || a.x - 1 == b.x) { // no diagonals
            if (a.y == b.y) {
                return true;
            } else {
                return false; 
            }
        }

        if (a.y + 1 == b.y || a.y - 1 == b.y) {
            if (a.x == b.x) {
                return true;
            } else {
                return false;
            }
        }
        
        return false; 
    }

    // where can robot go? 
    std::vector<Coords> neighbours(int x, int y) const {
        int dx[4] = {0, 1, 0, -1};
        int dy[4] = {-1, 0, 1, 0};
        std::vector<Coords> out;

        if (rows_[y][x] == '#') {
            return out;
        }

        for (int i = 0; i < 4; i++) {
            if (valid(x + dx[i], y + dy[i])) {
                out.push_back(Coords(x + dx[i], y + dy[i]));
            }
        }

        return out;
    }

    // split the floor into zones
    // a zone is a group of open locations a robot can drive between. 
    // a robot in one zone can never reach another zone
    // use BFS with queue<coords>
    std::vector<std::vector<Coords>> components() const {
        std::vector<std::vector<Coords>> zones;
        std::vector<std::vector<bool>> seen(width(), std::vector<bool>(height(), false)); // for bfs 
        // seen[x][y]

        Queue<Coords> zoneCoords;
        std::vector<Coords> zone; 
        
        for (int x = 0; x < width(); x++) {
            for (int y = 0; y < height(); y++) {
                if (valid(x, y) && seen[x][y] == false) {
                    Queue<Coords> zoneCoords;
                    std::vector<Coords> zone; 

                    seen[x][y] = true; 
                    Coords start = Coords(x, y);
                    zone.push_back(start);
                    zoneCoords.enqueue(start);

                    while (!zoneCoords.empty()) {
                        Coords c = zoneCoords.front();
                        zoneCoords.dequeue();

                        for (Coords n: neighbours(c.x, c.y)) {
                            if (seen[n.x][n.y] == false) {
                                seen[n.x][n.y] = true;

                                zone.push_back(n);
                                zoneCoords.enqueue(n);
                            }
                        }
                    }

                    zones.push_back(zone);
                    
                }

                
            }
        }

        return zones;

    }


private:
    std::vector<std::string> rows_;
};

// D: drop off dock where robots deliver items
// S: pickup station where robots collect items 
// C: charging spot where robot recharges battery