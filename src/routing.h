#pragma once
#include <vector>
#include <algorithm>
#include <climits>
#include <cmath>
#include "ds/queue.h"
#include "ds/heap.h"
#include "warehouse_map.h"
#include "reservation_table.h"

// how an individual robot makes its way through a map
// returns locations to walk, from start to goal, in the fewest steps possible
// returns empty list if theres no route
inline std::vector<Coords> shortest_path(const WarehouseMap& map, Coords start, Coords goal) {
    std::vector<Coords> path;

    if (!map.valid(start.x, start.y) || !map.valid(goal.x, goal.y)) {
        return {};
    }

    std::vector<std::vector<bool>> seen(map.width(), std::vector<bool>(map.height(), false)); // parent[x][y]
    std::vector<std::vector<Coords>> parent(map.width(), std::vector<Coords>(map.height(), Coords(-1, -1)));

    Queue<Coords> queue;  

    seen[start.x][start.y] = true;
    queue.enqueue(start);
    while (!queue.empty()) {
        Coords c = queue.front();
        queue.dequeue();
        if (c == goal) {
            break;
        }

        for (Coords n: map.neighbours(c.x, c.y)) {
            if (seen[n.x][n.y] == false) {
                seen[n.x][n.y] = true;
                parent[n.x][n.y] = c;
                queue.enqueue(n);
            }
        }
    }

    if (seen[goal.x][goal.y] == false) {
        return {};
    }

    for (Coords curr = goal; !(curr == start); curr = parent[curr.x][curr.y]) {
        path.push_back(curr);
    }
    path.push_back(start);
    
    std::reverse(path.begin(), path.end());
    return path;
}

// BFS finds the fewest-step route. It's the simplest, and it's your answer key, since you can trust it to check the others.
// A* is Dijkstra with a guess of the distance to the goal. It checks fewer locations, which matters on big maps, and later steps (robots reserving locations in space and time) build on it.
// In the final simulator: every robot asks the planner for a route, and A* answers. Later it's extended so robots don't collide and so they avoid people.

struct OpenItem {
    int score;
    Coords coordinates; 
    OpenItem(): score(0) {}
    OpenItem(int score, Coords coordinates): score(score), coordinates(coordinates) {}
    bool operator < (const OpenItem& o) const {
        return score < o.score;
    }
};

// A* is the robot's GPS 
struct SearchResult {
    std::vector<Coords> path;
    int expanded = 0; // how many locations were taken off the heap and examined
};

// the robot's rough sense of "how far is the goal?", ignoring walls.
inline int guess(Coords a, Coords b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    int ret = abs(dx) + abs(dy); // heuristic calculation
    return ret;
}

// the planner every robot will ask for a route.
// use_guess = false turns the guess off, which makes this Dijkstra.
inline SearchResult astar(const WarehouseMap& map, Coords start, Coords goal, bool use_guess = true) {
    SearchResult result;

    if (!map.valid(start.x, start.y) || !map.valid(goal.x, goal.y)) {
        return {};
    }

    std::vector<std::vector<int>> g(map.width(), std::vector<int>(map.height(), INT_MAX));
    std::vector<std::vector<bool>> closed(map.width(), std::vector<bool>(map.height(), false));
    std::vector<std::vector<Coords>> parent(map.width(), std::vector<Coords>(map.height(), Coords(-1, -1)));

    Heap<OpenItem> to_visit; // open 
    g[start.x][start.y] = 0;
    int start_score = use_guess ? guess(start, goal) : 0;
    to_visit.push(OpenItem(start_score, start));

    while (!to_visit.empty()) {
        OpenItem loc = to_visit.top();
        Coords c = loc.coordinates;

        to_visit.pop();

        if (closed[c.x][c.y] == false) {
            closed[c.x][c.y] = true;
            result.expanded++;
        } else {
            continue;
        }

        if (c == goal) {
            break;
        }
   
        for (Coords n: map.neighbours(c.x, c.y)) {
            int new_g = g[c.x][c.y] + 1; 
            if (new_g < g[n.x][n.y]) {
                g[n.x][n.y] = new_g;
                parent[n.x][n.y] = c;
                int h_score = use_guess ? guess(n, goal) : 0;
                to_visit.push(OpenItem(new_g + h_score, n));
            }

        }
    }

    if (closed[goal.x][goal.y] == false) {
        return {};
    }

    for (Coords curr = goal; !(curr == start); curr = parent[curr.x][curr.y]) {
        result.path.push_back(curr);
    }
    result.path.push_back(start);
    
    std::reverse(result.path.begin(), result.path.end());
    return result;
}

struct State {
    Coords location;
    int tick = 0; 
    int parent = -1; // index in the list of states it came from
};

struct TimedOpenItem {
    int score;
    int index; 
    // Coords coordinates; no coordinates this time bc the same location can eb reached more than once
    // Once record holds the location, the heap item only has to point at its entry. It doesn't need the coordinates as well.
    TimedOpenItem(): score(0), index(0) {}
    TimedOpenItem(int score, int index): score(score), index(index) {}
    bool operator < (const TimedOpenItem& o) const {
        return score < o.score;
    }
};

// true if nobody uses this location from just after tick "from" up to tick "until"
// a robot that finishes parks on its goal, so the goal must stay free after it arrives.
inline bool goal_stays_free(const ReservationTable& table, Coords goal, int from, int until) {
    for (int t = from + 1; t <= until; t++) {
        if (!table.is_free(goal, t)) {
            return false;
        }
    }
    return true;
}

inline SearchResult SpaceTimeAStar(const WarehouseMap& map, Coords start, Coords goal, const ReservationTable& table, int tick, int time_cap, bool keep_goal_clear) {
    SearchResult result;
    if (!map.valid(start.x, start.y) || !map.valid(goal.x, goal.y)) {
        return {};
    }

    HashTable<bool> closed;
    std::vector<State> record;

    Heap<TimedOpenItem> to_visit; // open

    State first;
    first.location = start; 
    first.tick = tick; 
    first.parent = -1;
    record.push_back(first);
    to_visit.push(TimedOpenItem(guess(start, goal), 0));

    while (!to_visit.empty()) {
        TimedOpenItem item = to_visit.top();
        State curr = record[item.index];
        to_visit.pop();

        int key = table.location_key(curr.location, curr.tick);

        if (!closed.contains(key)) {
            closed.put(key, true);
            result.expanded++;
        } else {
            continue;
        }

        if (curr.location == goal && (!keep_goal_clear || goal_stays_free(table, goal, curr.tick, tick + time_cap))) {
            for (int i = item.index; i != -1; i = record[i].parent) {
                result.path.push_back(record[i].location);
            }
            std::reverse(result.path.begin(), result.path.end());
            return result;
        }

        if (curr.tick - tick >= time_cap) {
            continue;
        }

        std::vector<Coords> candidates = map.neighbours(curr.location.x, curr.location.y);
        candidates.push_back(curr.location);

        for (Coords n: candidates) {
            int next_tick = curr.tick + 1;
            if (!table.is_free(n, next_tick)) {
                continue;
            }

            if (!(n == curr.location) && table.blocked(curr.location, n, curr.tick)) {
                continue;
            }

            State s;
            s.location = n;
            s.tick = next_tick;
            s.parent = item.index; 
            record.push_back(s);

            int g = next_tick - tick + guess(n, goal);
            to_visit.push(TimedOpenItem(g, static_cast<int>(record.size() - 1)));

        }
        
    }

    return {};

}