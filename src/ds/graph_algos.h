#pragma once
#include <climits>
#include "graph.h"
#include "queue.h"

// routing questions over the warehouse map.

namespace GraphAlgos {

// the fewest aisles a robot must drive from start to every other location.
inline void bfs(const Graph& g, int start, int* dist, int* parent) {  
    for (int i = 0; i < g.num_vertices(); i++) { 
        dist[i] = -1; // mark as unvisited
        parent[i] = -1;
    }

    dist[start] = 0;
    Queue<int> toExplore; // bag
    toExplore.enqueue(start);

    while (!toExplore.empty()) {
        int v = toExplore.front();
        toExplore.dequeue(); // 
        for (const Graph::Edge* e = g.edges_of(v); e != nullptr; e = e->next) {
            int w = e->to;
            if (dist[w] == -1) {
                dist[w] = dist[v] + 1; // mark as visited
                parent[w] = v; // mark as discovery
                toExplore.enqueue(w);
            }
        }
    }

}

// how many aisles between two locations (fewest stops), -1 if the robot cannot get there. 
inline int shortest_path_length(const Graph& g, int start, int end) {
    int n = g.num_vertices();
    int* d = new int[n];
    int* p = new int[n];

    bfs(g, start, d, p);
    
    int result = d[end];
    delete[] d; // remember to clean up heap
    delete[] p;

    return result;
}

// the cheapest aisle (smallest weight) reachable from start.
inline int min_edge_weight(const Graph& g, int start) {
    int n = g.num_vertices();
    int * dist = new int[n];

    int smallest = INT_MAX; 

    for (int i = 0; i < g.num_vertices(); i++) {
        dist[i] = -1; // mark as unvisited
    }

    dist[start] = 0; //
    Queue<int> bag;
    bag.enqueue(start);

    while (!bag.empty()) {
        int v = bag.front();
        bag.dequeue(); //////
        for (const Graph::Edge * e = g.edges_of(v); e != nullptr; e = e->next) {
            int w = e->to;
            if (e->weight < smallest) {
                smallest = e->weight;
            }

            if (dist[w] == -1) {
                dist[w] = dist[v] + 1;
                bag.enqueue(w); 
            }
        }

    }

    delete[] dist;

    if (smallest == INT_MAX) { // haven't seen an aisle yet 
        return -1; 
    }

    return smallest; 

}

// distance from every location to its NEAREST charging station
// basically add all the sources to the queue first, mark those as 0, and then do regular bfs
inline void multi_source_bfs(const Graph& g, const int* sources, int numSources, int* dist) {
    Queue<int> bag;
    for (int i = 0; i < g.num_vertices(); i++) {
        dist[i] = -1;
    }

    for (int i = 0; i < numSources; i++) {
        // dist[i] = 0;
        // bag.enqueue(i);

        int s = sources[i];
        dist[s] = 0;
        bag.enqueue(s);
    }

    while (!bag.empty()) {
        int v = bag.front();
        bag.dequeue();

        for (const Graph::Edge * e = g.edges_of(v); e != nullptr; e = e->next) {
            int w = e->to;
                if (dist[w] == -1) {
                dist[w] = dist[v] + 1;
                bag.enqueue(w);
            }

        }
    }

}

// explore a whole zone aisle by aisle, as deep as possible first.
// (count must be a reference parameter, int&, so every recursive call shares one counter.)
inline void dfs_visit(const Graph& g, int v, bool* visited, int* order, int& count) {
    visited[v] = true;
    order[count] = v;
    count++;

    for (const Graph::Edge * e = g.edges_of(v); e != nullptr; e = e->next) {
        int w = e->to;
        if (!visited[w]) {
            dfs_visit(g, w, visited, order, count);
        }
        // else: w was already visited, so this aisle is a back edge (or the one we arrived by), skip it

    }
}

inline int dfs(const Graph& g, int start, int* order) {
    int n = g.num_vertices();
    bool * visited = new bool[n];
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }

    int count = 0;
    dfs_visit(g, start, visited, order, count);
    delete[] visited;

    return count; 
}

// give every location a zone id, and report how many zones the
// warehouse has. 
inline void label_visit(const Graph& g, int v, int id, int* label) {
    label[v] = id;

    for (const Graph::Edge * e = g.edges_of(v); e != nullptr; e = e->next) {
        if(label[e->to] == -1) {
            label_visit(g, e->to, id, label);
        }
        
    }

}

inline int label_components(const Graph& g, int* label) {
    int id = 0;
    int n = g.num_vertices();

    for (int i = 0; i < n; i++) {
        label[i] = -1;
    }


    for (int v = 0; v < n; v++) {
        if (label[v] == -1) {
            label_visit(g, v, id, label);
            id++;
        }
    }

    return id; 
}

} // namespace GraphAlgos