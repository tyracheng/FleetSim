#pragma once
#include <vector>
#include <algorithm>
#include "ds/queue.h"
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