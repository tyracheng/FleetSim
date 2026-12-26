#pragma once
#include <vector>
#include <algorithm>
#include <climits>
#include <cmath>
#include "ds/queue.h"
#include "ds/heap.h"
#include "warehouse_map.h"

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

    // g[x][y] = the fewest steps found so far to reach (x, y). INT_MAX means "not reached yet"
    std::vector<std::vector<int>> g(map.width(), std::vector<int>(map.height(), INT_MAX));
    // closed[x][y] = true once (x, y) has been taken off the heap and examined
    std::vector<std::vector<bool>> closed(map.width(), std::vector<bool>(map.height(), false));
    // parent[x][y] = the location the robot came from to reach (x, y)
    std::vector<std::vector<Coords>> parent(map.width(), std::vector<Coords>(map.height(), Coords(-1, -1)));

    Heap<OpenItem> to_visit; // open 
    g[start.x][start.y] = 0;
    // a location's score is: g + guess(location, goal) 
    // If use_guess is false, the guess is 0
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

    // TODO 5: if the goal was never reached, return result (empty path).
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