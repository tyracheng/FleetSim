#pragma once

// Assume u != v and no duplicate edges.

class Graph {
public:
    struct Edge {
        int to;
        int weight;
        Edge* prev;
        Edge* next;
    };

private:
    int n_; //how many locations exist. vertices
    int capacity_; // how many cells adj_ has (>= n_)
    int edges_; // how many aisles (each counted once)
    Edge** adj_; // array of chain heads, same idea as HashTable buckets

    void grow() {
        int oldCap = capacity_;
        Edge** oldAdj = adj_;

        capacity_ = capacity_ * 2;
        adj_ = new Edge*[capacity_];

        for (int i = 0; i < capacity_; i++) {
            adj_[i] = nullptr;
        }

        for (int i = 0; i < oldCap; i++) {
            adj_[i] = oldAdj[i];
        }

        delete[] oldAdj;
    }

public:
    // a warehouse with n locations and no aisles built yet.
    Graph(int n) {
        n_ = n;
        capacity_ = n;
        edges_ = 0; 
        adj_ = new Edge*[capacity_];

        for (int i = 0; i < capacity_; i++) {
            adj_[i] = nullptr;
        }
    }

    // tear down the whole map.
    ~Graph() {
        for (int i = 0; i < capacity_; i++) {
            Edge * curr = adj_[i];
            while (curr != nullptr) {
                Edge * temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] adj_;
    }

    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    // a new location is built; returns its id.
    int add_vertex() {
        if (n_ == capacity_) {
            grow();
        }

        int id = n_;

        n_++;
        return id;
    }

    // build an aisle between u and v (a robot can drive both ways).
    void add_edge(int u, int v, int weight) {
        Edge * eu = new Edge{v, weight, nullptr, adj_[u]}; 
        Edge * ev = new Edge{u, weight, nullptr, adj_[v]}; 

        if (adj_[u] != nullptr) {
            adj_[u]->prev = eu;
        }
        adj_[u] = eu;

        if (adj_[v] != nullptr) {
            adj_[v]->prev = ev;
        }
        adj_[v] = ev;

        edges_++;
    }

    // an aisle is blocked (spill, broken shelf).
    bool remove_edge(int u, int v) {
        bool removed = remove_edge_helper(u, v) && remove_edge_helper(v, u);
        if (removed) {
            edges_--;
        }
        return removed;

    }

    bool remove_edge_helper(int u, int v) {
        Edge * curr = adj_[u];

        while (curr != nullptr) {
            if (curr->to == v) {
                if (curr->next != nullptr) {
                    if (curr == adj_[u]) {
                        adj_[u] = curr->next;
                        curr->next->prev = curr->prev;
                    } else {
                        curr->next->prev = curr->prev;
                        curr->prev->next = curr->next;
                    }
                } else {
                    if (curr == adj_[u]) {
                        adj_[u] = curr->next;
                    } else {
                        curr->prev->next = curr->next;
                    }

                }

                delete curr; 
                return true;
            }

            curr = curr->next;
        }
        return false;
    }

    // a location is closed for good, every aisle touching it is gone.
    void remove_vertex(int v) {
        while (adj_[v] != nullptr) {
            remove_edge(v, adj_[v] ->to);
        }
    }

    // is there a direct aisle from u to v?
    bool has_edge(int u, int v) const {
        Edge * curr = adj_[u]; 

        while (curr != nullptr) {
            if (curr->to == v) {
                return true;
            }

            curr = curr->next;
        }

        return false; 
    }

    // how many aisles meet at this location (how busy a junction is).
    int degree(int v) const {
        Edge * curr = adj_[v]; 
        int count = 0;
        while (curr != nullptr) {
            count++;
            curr = curr->next;
        }

        return count;
    }

    const Edge* edges_of(int v) const {
        return adj_[v]; 
    }

    int num_vertices() const {
        return n_; 
    }

    int num_edges() const {
        return edges_; 
    }
};