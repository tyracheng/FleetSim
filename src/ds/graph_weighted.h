#pragma once
#include "graph.h"
#include "heap.h"
#include "disjoint_sets.h" 

namespace GraphAlgos { // REDO EVERYTHING... 

// waiting entry for dijkstra and prim: "location v is reachable at cost key".
struct HeapItem {
    int key; // priority number the heap sorts by
    int v; // location number this entry is about
    bool operator<(const HeapItem& o) const {
        if (key != o.key) {
            return key < o.key; // my key's smaller, so yes, come out before o's 
        } else {
            return v < o.v;
        }
    }
};

// kruskal's sorted list entry: one aisle between u and v with weight w.
struct EdgeItem {
    int w; // weight
    int u; // location 1
    int v; // location 2
    bool operator<(const EdgeItem& o) const {
        if (w != o.w) {
            return w < o.w;
        } else {
            if (u != o.u) { // smaller id (location number) comes first 
                return u < o.u;
            } else {
                return v < o.v;
            }
        }
    }
};

// "robot wants to claim vertex, at total travel time key".
struct Frontier {
    long key; // priority number the heap sorts by
    int vertex; // location number this entry is about
    int robot; // which robot is making this claim
    bool operator<(const Frontier& o) const {
        if (key != o.key) {
            return key < o.key;
        } else {
            if (vertex != o.vertex) {
                return vertex < o.vertex;
            } else {
                return robot < o.robot; 
            }
        }

    }
};

// fastest travel time (sum of aisle weights) from a dock to every location. bfs + heap
// dist and parent are made by the caller, one slot per location.
inline void dijkstra(const Graph& g, int start, int* dist, int* parent) {
    int n = g.num_vertices();
    bool * done = new bool[n]; // fastest route to this location is final
    Heap<HeapItem> priorityQueue;

    for (int i = 0; i < n; i++) {
        dist[i] = -1;
        parent[i] = -1;
        done[i] = false; 
    }

    dist[start] = 0;
    priorityQueue.push({0, start}); // distance for every vertex in it

    while (!priorityQueue.empty()) {
        HeapItem item = priorityQueue.pop();
        if (done[item.v] == false) {
            done[item.v] = true; // shortest path found
            for (const Graph::Edge * e = g.edges_of(item.v); e != nullptr; e = e->next) {
                int w = e->to;
                int newCost = dist[item.v] + e->weight;
                if (done[w] == false && (dist[w] == -1 || newCost < dist[w])) {
                    dist[w] = newCost; 
                    parent[w] = item.v;
                    priorityQueue.push({newCost, w});
                }
            }
        }
    }

    delete[] done;
}

// the route a robot drives from start to end, as a list of locations.
// path is made by the caller (one slot per location). 
// returns how many locations are in the route (start and end included), or -1 if end can't be reached.
inline int shortest_route(const Graph& g, int start, int end, int* path) {
    int n = g.num_vertices();
    int * dist = new int[n];
    int * parent = new int[n];
    dijkstra(g, start, dist, parent);

    if (dist[end] == -1) {
        delete[] dist;
        delete[] parent;
        return -1;
    }

    int curr = end;
    int count = 0; // how many locations? 
    while (curr != -1) { // walking from end back to start, counting steps
        count++;
        curr = parent[curr]; 
    }

    curr = end;
    for (int i = count - 1; i >= 0; i--) {
        path[i] = curr;
        curr = parent[curr];
    }

    delete[] dist;
    delete[] parent;

    return count;

}

// keep the lowest-travel-time set of aisles that leaves the zone connected.
inline int prim(const Graph& g, int start, int* parent) {
    int n = g.num_vertices();
    bool * inTree = new bool[n];
    int * best = new int[n];

    for (int i = 0; i < n; i++) {
        parent[i] = -1;
        inTree[i] = false;
        best[i] = -1;
    }

    Heap<HeapItem> priorityQueue;
    best[start] = 0;
    priorityQueue.push({0, start});
    int total = 0;

    while (!priorityQueue.empty()) {
        HeapItem item = priorityQueue.pop();

        if (inTree[item.v] == false) {
            inTree[item.v] = true;
            total += item.key;

            for (const Graph::Edge * e = g.edges_of(item.v); e != nullptr; e = e->next) {
                int w = e->to;
                if (inTree[w] == false && (best[w] == -1 || e->weight < best[w])) {
                    best[w] = e->weight;
                    parent[w] = item.v;
                    priorityQueue.push({e->weight, w});
                }
            }
        }
    }

    delete[] inTree;
    delete[] best;
    
    return total;

}

// keep the lowest-travel-time aisles that leave each zone connected.
inline int kruskal(const Graph& g, int* us, int* vs, int* ws) {
    int n = g.num_vertices();
    Heap<EdgeItem> priorityQueue; 

    DisjointSets disjointSets;
    disjointSets.addelements(g.num_vertices());
    int count = 0;

    for (int u = 0; u < n; u++) {
        for (const Graph::Edge * e = g.edges_of(u); e != nullptr; e = e->next) {
            if (u < e->to) {
                priorityQueue.push({e->weight, u, e->to});
            }
        }
    }

    while (!priorityQueue.empty()) {
        EdgeItem e = priorityQueue.pop();
        if (disjointSets.same_set(e.u, e.v) == false) {
            disjointSets.setunion(e.u, e.v);
            us[count] = e.u;
            vs[count] = e.v;
            ws[count] = e.w;
            count++;
        }
    }

    return count; 

}

// FLEETSIM: every robot claims the locations it can reach fastest. PA3 Crystals::grow.
// robots[r] = the location robot r starts at (all different). owner[v] = the robot that
// claims v (-1 if none can reach it), cost[v] = that robot's travel time (-1 if none).
// TODO (follow PA3 grow):
//   1) set owner[i] = -1 and cost[i] = -1 for all.
//   2) each robot r claims its own location: owner = r, cost = 0.
//   3) Heap<Frontier> pq. For r = 0, 1, ...: for each aisle e out of robots[r]: if
//      e->to is unclaimed, push {e->weight, e->to, r}.
//   4) while pq isn't empty: pop f. If owner[f.vertex] != -1, skip. Otherwise claim it:
//      owner = f.robot, cost = f.key. Then for each aisle e out of f.vertex: if e->to is
//      unclaimed, push {f.key + e->weight, e->to, f.robot}.
inline void claim_territories(const Graph& g, const int* robots, int numRobots,
                              int* owner, int* cost) {
    int n = g.num_vertices();
    for (int i = 0; i < n; i++) {
        owner[i] = -1;
        cost[i] = -1;
    }

    for (int r = 0; r < numRobots; r++) {
        int loc = robots[r]; // location loc where robots start
        owner[loc] = r;
        cost[loc] = 0;
    }

    Heap<Frontier> priorityQueue; 
    for (int r = 0; r < numRobots; r++) {
        for (const Graph::Edge * e = g.edges_of(robots[r]); e != nullptr; e = e->next) {
            if (owner[e->to] == -1) {
                priorityQueue.push({e->weight, e->to, r});
            }
        }
    }

    while (!priorityQueue.empty()) {
        Frontier f = priorityQueue.pop();
        if (owner[f.vertex] == -1) {
            owner[f.vertex] = f.robot;
            cost[f.vertex] = f.key;

            for (const Graph::Edge * e = g.edges_of(f.vertex); e != nullptr; e = e->next) {
                if (owner[e->to] == -1) {
                    priorityQueue.push({f.key + e->weight, e->to, f.robot});
                }
            }
        }


    }
}

} // namespace GraphAlgos