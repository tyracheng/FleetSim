#pragma once
#include "graph.h"
#include "heap.h"
#include "disjoint_sets.h" 

namespace GraphAlgos {

// Waiting entry for Dijkstra and Prim: "location v is reachable at cost key".
struct HeapItem {
    int key;
    int v;
    bool operator<(const HeapItem& o) const {
        // TODO: smaller key comes out first; if keys are equal, smaller v first.
        return false;
    }
};

// Kruskal's sorted list entry: one aisle between u and v with weight w.
struct EdgeItem {
    int w;
    int u;
    int v;
    bool operator<(const EdgeItem& o) const {
        // TODO: smaller weight first; if equal, smaller u first, then smaller v.
        return false;
    }
};

// PA3 Frontier: "robot wants to claim vertex, at total travel time key".
struct Frontier {
    long key;
    int vertex;
    int robot;
    bool operator<(const Frontier& o) const {
        // TODO (PA3 order): smaller key first; equal keys: smaller vertex first;
        //                   equal keys and vertex: smaller robot first.
        return false;
    }
};

// FLEETSIM: fastest travel time (sum of aisle weights) from a dock to every location.
// Notes: Dijkstra. dist[v] = -1 if v can't be reached. parent[v] = the location you
// came from on the fastest route (-1 for start and unreachable ones).
// dist and parent are made by the caller, one slot per location.
// TODO:
//   1) set every dist[i] and parent[i] to -1.
//   2) make a bool array `done` (all false) for "fastest route to this location is final".
//      Remember to delete[] it.
//   3) Heap<HeapItem> pq; dist[start] = 0; push {0, start}.
//   4) while pq isn't empty: pop an item. If done[item.v], skip it (stale entry).
//      Otherwise mark it done, then for each aisle e out of item.v (w = e->to):
//      newCost = dist[item.v] + e->weight. If w isn't done and (dist[w] == -1 or
//      newCost < dist[w]): update dist[w], set parent[w], push {newCost, w}.
inline void dijkstra(const Graph& g, int start, int* dist, int* parent) {
}

// FLEETSIM: the route a robot drives from start to end, as a list of locations.
// path is made by the caller (one slot per location). Returns how many locations are
// in the route (start and end included), or -1 if end can't be reached.
// TODO:
//   1) make local dist and parent arrays (new int[n]) and call dijkstra.
//   2) if dist[end] == -1: delete[] both and return -1.
//   3) walk from end back to start with parent[] (end, parent[end], ...), counting steps.
//   4) fill path so path[0] is start and path[count-1] is end (the walk gave it backwards).
//   5) delete[] both arrays, return the count.
inline int shortest_route(const Graph& g, int start, int end, int* path) {
    return -2;
}

// FLEETSIM: cheapest set of aisles that keeps start's whole zone connected.
// Notes: Prim. Returns the total weight of those aisles. parent[v] = the location v was
// attached from (-1 for start and for locations outside start's zone).
// Unlike Dijkstra, an entry's key is just ONE aisle's weight, not a running total.
// TODO:
//   1) set parent[i] = -1 for all; make bool array inTree (all false) and int array best
//      (all -1: cheapest aisle seen into each location). delete[] both at the end.
//   2) Heap<HeapItem> pq; best[start] = 0; push {0, start}; total = 0.
//   3) while pq isn't empty: pop. If inTree[item.v], skip. Mark it, add item.key to total.
//      For each aisle e out of item.v (w = e->to): if w isn't in the tree and
//      (best[w] == -1 or e->weight < best[w]): best[w] = e->weight, parent[w] = item.v,
//      push {e->weight, w}.
//   4) delete[] the arrays and return total.
inline int prim(const Graph& g, int start, int* parent) {
    return -2;
}

// FLEETSIM: cheapest aisles keeping EVERY zone of the warehouse connected (a spanning
// forest). Lab_graphs findMST. Fills us[], vs[], ws[] with the chosen aisles, cheapest
// first, and returns how many were chosen. The caller makes the arrays, big enough for
// g.num_edges() entries.
// TODO:
//   1) Heap<EdgeItem> pq. For each location u, for each aisle e out of u: if u < e->to,
//      push {e->weight, u, e->to} (that takes each two-way aisle once, not twice).
//   2) DisjointSets ds; ds.addelements(g.num_vertices()).
//   3) count = 0. While pq isn't empty: pop an edge. If ds.same_set(u, v) it would close
//      a loop, so skip it. Otherwise ds.setunion(u, v), store it at index count, count++.
//   4) return count.
inline int kruskal(const Graph& g, int* us, int* vs, int* ws) {
    return -2;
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
}

} // namespace GraphAlgos