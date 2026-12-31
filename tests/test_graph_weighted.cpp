#include <cstdio>
#include "../src/ds/graph.h"
#include "../src/ds/graph_weighted.h"
using namespace GraphAlgos;

static int failures = 0;
static void check(bool ok, const char* name) {
    if (ok) printf("PASS: %s\n", name);
    else { printf("FAIL: %s\n", name); failures++; }
}

// zone A = {0..4}, zone B = {5,6}, location 7 alone
static void fill_warehouse(Graph& g) {
    g.add_edge(0, 1, 4);
    g.add_edge(0, 2, 1);
    g.add_edge(1, 3, 7);
    g.add_edge(2, 3, 2);
    g.add_edge(3, 4, 3);
    g.add_edge(5, 6, 9);
}

static void fill_path(Graph& g) {
    for (int i = 0; i + 1 < g.num_vertices(); i++) g.add_edge(i, i + 1, 1);
}

static bool edge_is(int a, int b, int x, int y) {
    return (a == x && b == y) || (a == y && b == x);
}

int main() {
    // ---------- dijkstra ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int dist[8], parent[8];
        dijkstra(g, 0, dist, parent);
        check(dist[0] == 0, "dijkstra: dist[start] is 0");
        check(dist[2] == 1, "dijkstra: 0 to 2 costs 1");
        check(dist[3] == 3, "dijkstra: 0 to 3 costs 3 (via 2, not via 1)");
        check(dist[1] == 4, "dijkstra: 0 to 1 costs 4");
        check(dist[4] == 6, "dijkstra: 0 to 4 costs 6");
        check(dist[5] == -1 && dist[6] == -1 && dist[7] == -1, "dijkstra: other zones are -1");
        check(parent[0] == -1, "dijkstra: parent[start] is -1");
        check(parent[2] == 0 && parent[3] == 2 && parent[4] == 3, "dijkstra: parents along 0-2-3-4");

        dijkstra(g, 4, dist, parent);
        check(dist[3] == 3 && dist[2] == 5 && dist[0] == 6 && dist[1] == 10,
              "dijkstra: distances from 4");

        Graph t(3);   // the direct aisle is slow: BFS would pick it, Dijkstra must not
        t.add_edge(0, 1, 10);
        t.add_edge(0, 2, 1);
        t.add_edge(2, 1, 1);
        int td[3], tp[3];
        dijkstra(t, 0, td, tp);
        check(td[1] == 2 && tp[1] == 2, "dijkstra: two cheap aisles beat one slow aisle");

        Graph p(1000);
        fill_path(p);
        int* pd = new int[1000];
        int* pp = new int[1000];
        dijkstra(p, 0, pd, pp);
        check(pd[999] == 999, "dijkstra: path of 1000");
        delete[] pd;
        delete[] pp;
    }

    // ---------- shortest_route ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int path[8];
        int n = shortest_route(g, 0, 4, path);
        check(n == 4 && path[0] == 0 && path[1] == 2 && path[2] == 3 && path[3] == 4,
              "shortest_route: 0 to 4 is 0,2,3,4");
        n = shortest_route(g, 4, 0, path);
        check(n == 4 && path[0] == 4 && path[1] == 3 && path[2] == 2 && path[3] == 0,
              "shortest_route: 4 to 0 is 4,3,2,0");
        n = shortest_route(g, 0, 0, path);
        check(n == 1 && path[0] == 0, "shortest_route: to itself is just that location");
        check(shortest_route(g, 0, 5, path) == -1, "shortest_route: other zone is -1");
    }

    // ---------- prim ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int parent[8];
        int total = prim(g, 0, parent);
        check(total == 10, "prim: zone A tree costs 10");
        check(parent[0] == -1 && parent[1] == 0 && parent[2] == 0 &&
              parent[3] == 2 && parent[4] == 3, "prim: zone A attaches 1,2 to 0; 3 to 2; 4 to 3");
        check(parent[5] == -1 && parent[6] == -1 && parent[7] == -1, "prim: other zones untouched");
        check(prim(g, 5, parent) == 9 && parent[6] == 5, "prim: zone B costs 9");
        check(prim(g, 7, parent) == 0, "prim: isolated location costs 0");

        Graph c(4);   // a ring with one cheap aisle: the tree drops one of the 5s
        c.add_edge(0, 1, 5);
        c.add_edge(1, 2, 5);
        c.add_edge(2, 3, 5);
        c.add_edge(3, 0, 2);
        int cp[4];
        check(prim(c, 0, cp) == 12, "prim: ring costs 12 from 0");
        check(prim(c, 2, cp) == 12, "prim: ring costs 12 from 2");
    }

    // ---------- kruskal ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int us[16], vs[16], ws[16];
        int n = kruskal(g, us, vs, ws);
        check(n == 5, "kruskal: warehouse picks 5 aisles (4 in zone A, 1 in zone B)");
        check(ws[0] == 1 && ws[1] == 2 && ws[2] == 3 && ws[3] == 4 && ws[4] == 9,
              "kruskal: picks cheapest first: 1,2,3,4,9");
        check(edge_is(us[0], vs[0], 0, 2), "kruskal: first aisle is 0-2");
        check(edge_is(us[1], vs[1], 2, 3), "kruskal: second aisle is 2-3");
        check(edge_is(us[2], vs[2], 3, 4), "kruskal: third aisle is 3-4");
        check(edge_is(us[3], vs[3], 0, 1), "kruskal: fourth aisle is 0-1 (1-3 would close a loop)");
        check(edge_is(us[4], vs[4], 5, 6), "kruskal: last aisle is 5-6");

        Graph c(4);
        c.add_edge(0, 1, 5);
        c.add_edge(1, 2, 5);
        c.add_edge(2, 3, 5);
        c.add_edge(3, 0, 2);
        int cu[8], cv[8], cw[8];
        int cn = kruskal(c, cu, cv, cw);
        int sum = 0;
        for (int i = 0; i < cn; i++) sum += cw[i];
        check(cn == 3 && sum == 12, "kruskal: ring picks 3 aisles costing 12");

        Graph none(4);
        check(kruskal(none, us, vs, ws) == 0, "kruskal: no aisles picks 0");

        Graph p(1000);
        fill_path(p);
        int* pu = new int[1000];
        int* pv = new int[1000];
        int* pw = new int[1000];
        check(kruskal(p, pu, pv, pw) == 999, "kruskal: path of 1000 keeps all 999 aisles");
        delete[] pu;
        delete[] pv;
        delete[] pw;
    }

    // ---------- claim_territories ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int owner[8], cost[8];

        int r1[] = {0, 4};
        claim_territories(g, r1, 2, owner, cost);
        check(owner[0] == 0 && owner[4] == 1, "claim: robots own their own locations");
        check(cost[0] == 0 && cost[4] == 0, "claim: own locations cost 0");
        check(owner[2] == 0 && cost[2] == 1, "claim: 2 goes to robot 0 at cost 1");
        check(owner[1] == 0 && cost[1] == 4, "claim: 1 goes to robot 0 at cost 4");
        check(owner[3] == 0 && cost[3] == 3, "claim: 3 is a tie (3 from each), lower robot wins");
        check(owner[5] == -1 && owner[6] == -1 && owner[7] == -1 &&
              cost[5] == -1 && cost[7] == -1, "claim: locations nobody reaches stay -1");

        int r2[] = {0, 6};
        claim_territories(g, r2, 2, owner, cost);
        check(owner[3] == 0 && owner[4] == 0 && cost[4] == 6, "claim: robot 0 gets all of zone A");
        check(owner[5] == 1 && cost[5] == 9 && owner[6] == 1, "claim: robot 1 gets zone B");
        check(owner[7] == -1, "claim: isolated location unclaimed");

        Graph tie(3);
        fill_path(tie);
        int tr[] = {0, 2};
        int to[3], tc[3];
        claim_territories(tie, tr, 2, to, tc);
        check(to[1] == 0 && tc[1] == 1, "claim: middle tie goes to robot 0");

        Graph p(1000);
        fill_path(p);
        int* po = new int[1000];
        int* pc = new int[1000];
        int pr[] = {0, 999};
        claim_territories(p, pr, 2, po, pc);
        check(po[499] == 0 && pc[499] == 499, "claim: path, 499 belongs to robot 0");
        check(po[500] == 1 && pc[500] == 499, "claim: path, 500 belongs to robot 1");
        delete[] po;
        delete[] pc;
    }

    printf("\n%s (%d failed)\n", failures == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED", failures);
    return failures == 0 ? 0 : 1;
} // clang++ -std=c++17 -Wall -Wextra -g tests/test_graph_weighted.cpp -o test_w && ./test_w