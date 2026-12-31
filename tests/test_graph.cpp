#include <iostream>
#include "../src/ds/graph.h"

static int passed = 0;
static int failed = 0;

void check(bool ok, const char* name) {
    if (ok) { passed++; std::cout << "PASS: " << name << "\n"; }
    else    { failed++; std::cout << "FAIL: " << name << "\n"; }
}

// every chain must be consistent in both directions
bool chain_ok(const Graph& g, int v) {
    const Graph::Edge* e = g.edges_of(v);
    if (e != nullptr && e->prev != nullptr) return false;
    while (e != nullptr) {
        if (e->next != nullptr && e->next->prev != e) return false;
        e = e->next;
    }
    return true;
}

int main() {
    {
        Graph g(5);
        check(g.num_vertices() == 5, "new graph has 5 vertices");
        check(g.num_edges() == 0, "new graph has 0 edges");
        check(g.degree(0) == 0 && g.degree(4) == 0, "isolated vertices have degree 0");
        check(!g.has_edge(0, 1), "no edge in empty graph");
    }
    {
        Graph g(5);
        g.add_edge(0, 1, 4);
        g.add_edge(0, 2, 1);
        g.add_edge(2, 1, 2);
        check(g.num_edges() == 3, "3 edges counted once each");
        check(g.has_edge(0, 1) && g.has_edge(1, 0), "edge is two-way (0,1)");
        check(g.has_edge(2, 1) && g.has_edge(1, 2), "edge is two-way (2,1)");
        check(!g.has_edge(3, 4), "missing edge is false");
        check(g.degree(0) == 2 && g.degree(1) == 2 && g.degree(2) == 2, "degrees 2,2,2");
        check(g.degree(3) == 0, "vertex 3 still isolated");
        int sum = 0;
        for (const Graph::Edge* e = g.edges_of(0); e != nullptr; e = e->next) sum += e->weight;
        check(sum == 5, "weights leaving 0 sum to 5");
        check(chain_ok(g, 0) && chain_ok(g, 1) && chain_ok(g, 2), "prev/next links consistent");
    }
    {
        Graph g(5);
        g.add_edge(0, 1, 4);
        g.add_edge(0, 2, 1);
        g.add_edge(2, 1, 2);
        check(g.remove_edge(0, 1), "remove (0,1) returns true");
        check(!g.has_edge(0, 1) && !g.has_edge(1, 0), "(0,1) gone from both sides");
        check(g.num_edges() == 2, "num_edges is 2 after remove");
        check(!g.remove_edge(0, 1), "removing again returns false");
        check(!g.remove_edge(3, 4), "removing a never-built edge returns false");
        check(g.degree(0) == 1 && g.degree(1) == 1, "degrees updated");
        check(chain_ok(g, 0) && chain_ok(g, 1) && chain_ok(g, 2), "chains consistent after remove");
    }
    {
        // chain of vertex 3 has three nodes: remove middle, then head, then tail
        Graph g(5);
        g.add_edge(3, 0, 1);
        g.add_edge(3, 1, 1);
        g.add_edge(3, 2, 1);
        check(g.remove_edge(3, 1), "remove middle node of a chain");
        check(g.degree(3) == 2 && chain_ok(g, 3), "chain of 3 intact after middle removal");
        check(g.remove_edge(3, 2), "remove head node of a chain (front insert, so 2 is head)");
        check(g.degree(3) == 1 && chain_ok(g, 3), "chain intact after head removal");
        check(g.remove_edge(3, 0), "remove last remaining node");
        check(g.degree(3) == 0 && g.edges_of(3) == nullptr, "chain empty");
        check(g.num_edges() == 0, "all edges gone");
    }
    {
        Graph g(3);
        g.add_edge(0, 1, 7);
        int id = g.add_vertex();
        check(id == 3 && g.num_vertices() == 4, "add_vertex returns next id");
        g.add_edge(id, 0, 2);
        check(g.has_edge(3, 0) && g.has_edge(0, 3), "new vertex can get edges");
        check(g.has_edge(0, 1), "old edges survive");
        for (int i = 0; i < 50; i++) g.add_vertex();   // forces several grows
        check(g.num_vertices() == 54, "54 vertices after many add_vertex");
        check(g.has_edge(0, 1) && g.has_edge(3, 0) && g.num_edges() == 2, "edges survive grow");
        g.add_edge(53, 0, 1);
        check(g.has_edge(0, 53), "edge to a late vertex works");
    }
    {
        Graph g(4);
        g.add_edge(0, 1, 1);
        g.add_edge(1, 2, 1);
        g.add_edge(2, 3, 1);
        g.add_edge(0, 2, 1);
        g.remove_vertex(2);
        check(g.num_vertices() == 4, "remove_vertex keeps the id space");
        check(g.degree(2) == 0, "closed location has no aisles");
        check(!g.has_edge(0, 2) && !g.has_edge(1, 2) && !g.has_edge(3, 2), "no one points at it");
        check(g.has_edge(0, 1), "unrelated aisle survives");
        check(g.num_edges() == 1, "num_edges is 1");
        check(g.degree(0) == 1 && g.degree(1) == 1 && g.degree(3) == 0, "other degrees updated");
    }
    {
        Graph g(100);
        for (int i = 0; i < 99; i++) g.add_edge(i, i + 1, 1);
        check(g.num_edges() == 99, "path of 100 has 99 edges");
        bool ok = g.degree(0) == 1 && g.degree(99) == 1;
        for (int i = 1; i < 99; i++) if (g.degree(i) != 2) ok = false;
        check(ok, "path degrees 1,2,...,2,1");
    }

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
// clang++ -std=c++17 -Wall -Wextra -g tests/test_graph.cpp -o test_graph && ./test_graph