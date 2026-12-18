#include <cstdio>
#include "../src/ds/graph.h"
#include "../src/ds/graph_algos.h"
using namespace GraphAlgos;

static int failures = 0;
static void check(bool ok, const char* name) {
    if (ok) printf("PASS: %s\n", name);
    else { printf("FAIL: %s\n", name); failures++; }
}

// Warehouse: zone A = {0..4}, zone B = {5,6}, location 7 is alone.
// The graph is made by the test (Graph g(8)) and filled here, because Graph can't be copied.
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

int main() {
    // ---------- bfs ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int dist[8], parent[8];
        bfs(g, 0, dist, parent);
        check(dist[0] == 0, "bfs: dist[start] is 0");
        check(dist[1] == 1 && dist[2] == 1, "bfs: neighbours are 1 aisle away");
        check(dist[3] == 2, "bfs: dist[3] is 2");
        check(dist[4] == 3, "bfs: dist[4] is 3");
        check(dist[5] == -1 && dist[6] == -1 && dist[7] == -1, "bfs: other zones unreached (-1)");
        check(parent[0] == -1, "bfs: parent[start] is -1");
        check(parent[1] == 0 && parent[2] == 0, "bfs: parent of 1 and 2 is 0");
        check(parent[3] == 1 || parent[3] == 2, "bfs: parent of 3 is 1 or 2");
        check(parent[4] == 3, "bfs: parent of 4 is 3");

        Graph p(1000);
        fill_path(p);
        int* d = new int[1000];
        int* par = new int[1000];
        bfs(p, 0, d, par);
        check(d[999] == 999, "bfs: path of 1000, far end is 999 aisles away");
        delete[] d;
        delete[] par;
    }

    // ---------- shortest_path_length ----------
    {
        Graph g(8);
        fill_warehouse(g);
        check(shortest_path_length(g, 0, 4) == 3, "shortest_path_length: 0 to 4 is 3");
        check(shortest_path_length(g, 4, 0) == 3, "shortest_path_length: 4 to 0 is 3");
        check(shortest_path_length(g, 0, 3) == 2, "shortest_path_length: 0 to 3 is 2");
        check(shortest_path_length(g, 0, 0) == 0, "shortest_path_length: to itself is 0");
        check(shortest_path_length(g, 5, 6) == 1, "shortest_path_length: 5 to 6 is 1");
        check(shortest_path_length(g, 0, 5) == -1, "shortest_path_length: other zone is -1");
        check(shortest_path_length(g, 7, 0) == -1, "shortest_path_length: isolated start is -1");
    }

    // ---------- min_edge_weight ----------
    {
        Graph g(8);
        fill_warehouse(g);
        check(min_edge_weight(g, 0) == 1, "min_edge_weight: zone A from 0 is 1");
        check(min_edge_weight(g, 4) == 1, "min_edge_weight: zone A from 4 is 1");
        check(min_edge_weight(g, 5) == 9, "min_edge_weight: zone B from 5 is 9");
        check(min_edge_weight(g, 6) == 9, "min_edge_weight: zone B from 6 is 9");
        check(min_edge_weight(g, 7) == -1, "min_edge_weight: isolated location is -1");

        Graph c(4);
        c.add_edge(0, 1, 5);
        c.add_edge(1, 2, 5);
        c.add_edge(2, 3, 5);
        c.add_edge(3, 0, 2);
        check(min_edge_weight(c, 0) == 2, "min_edge_weight: smallest aisle can be a cross edge");
    }

    // ---------- multi_source_bfs ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int dist[8];

        int s1[] = {0, 4};
        multi_source_bfs(g, s1, 2, dist);
        check(dist[0] == 0 && dist[4] == 0, "multi_source_bfs: sources are 0");
        check(dist[1] == 1 && dist[2] == 1, "multi_source_bfs: 1 and 2 are 1 from source 0");
        check(dist[3] == 1, "multi_source_bfs: 3 is 1 from source 4");
        check(dist[5] == -1 && dist[6] == -1 && dist[7] == -1, "multi_source_bfs: unreached are -1");

        int s2[] = {0, 6};
        multi_source_bfs(g, s2, 2, dist);
        check(dist[3] == 2 && dist[4] == 3, "multi_source_bfs: 3 is 2 and 4 is 3 from source 0");
        check(dist[5] == 1 && dist[6] == 0, "multi_source_bfs: zone B from source 6");
        check(dist[7] == -1, "multi_source_bfs: isolated is -1");

        int s3[] = {7};
        multi_source_bfs(g, s3, 1, dist);
        check(dist[7] == 0, "multi_source_bfs: lone source is 0");
        check(dist[0] == -1 && dist[5] == -1, "multi_source_bfs: lone source reaches nothing");

        Graph p(1000);
        fill_path(p);
        int* d = new int[1000];
        int s4[] = {0, 999};
        multi_source_bfs(p, s4, 2, d);
        check(d[250] == 250, "multi_source_bfs: path, nearer to left source");
        check(d[499] == 499 && d[500] == 499, "multi_source_bfs: path, middle of two sources");
        check(d[900] == 99, "multi_source_bfs: path, nearer to right source");
        delete[] d;
    }

    // ---------- dfs ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int order[8];
        int count = dfs(g, 0, order);
        check(count == 5, "dfs: visits all 5 locations of zone A");
        check(order[0] == 0, "dfs: first visited is start");
        bool ok = true, dup = false;
        for (int i = 0; i < count; i++) {
            if (order[i] < 0 || order[i] > 4) ok = false;
            for (int j = i + 1; j < count; j++)
                if (order[i] == order[j]) dup = true;
        }
        check(ok, "dfs: only zone A locations visited");
        check(!dup, "dfs: no location visited twice");
        check(dfs(g, 7, order) == 1, "dfs: isolated location visits only itself");

        Graph p(1000);
        fill_path(p);
        int* o = new int[1000];
        int cnt = dfs(p, 0, o);
        bool inOrder = (cnt == 1000);
        for (int i = 0; i < cnt && i < 1000; i++)
            if (o[i] != i) inOrder = false;
        check(inOrder, "dfs: path of 1000 is visited in order 0..999");
        delete[] o;
    }

    // ---------- label_components ----------
    {
        Graph g(8);
        fill_warehouse(g);
        int label[8];
        int zones = label_components(g, label);
        check(zones == 3, "label_components: 3 zones");
        check(label[0] == label[1] && label[1] == label[2] &&
              label[2] == label[3] && label[3] == label[4],
              "label_components: zone A has one label");
        check(label[5] == label[6], "label_components: zone B has one label");
        check(label[0] != label[5] && label[0] != label[7] && label[5] != label[7],
              "label_components: different zones have different labels");
        bool nonneg = true;
        for (int i = 0; i < 8; i++) if (label[i] < 0) nonneg = false;
        check(nonneg, "label_components: every location gets a label");

        Graph iso(4);
        int l4[4];
        check(label_components(iso, l4) == 4, "label_components: 4 isolated locations is 4 zones");

        Graph p(1000);
        fill_path(p);
        int* l = new int[1000];
        check(label_components(p, l) == 1, "label_components: path is 1 zone");
        delete[] l;
    }

    printf("\n%s (%d failed)\n", failures == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED", failures);
    return failures == 0 ? 0 : 1;
}