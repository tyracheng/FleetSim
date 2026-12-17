#pragma once

// Connected zones of the warehouse.
//   element = a location id (0..n-1)
//   set     = a zone: locations that can reach each other
//   find    = which zone is this shelf in? (returns the zone's representative)
//   setunion= an aisle opens and two zones merge
//   size    = how many locations are in this shelf's zone

class DisjointSets {
private:
    int* s_;
    int n_; // how many elements exist
    int capacity_; // how many cells s_ has (>= n_)

    void ensure_capacity(int needed) {
        if (capacity_ >= needed) {
            return;
        }
        
        int oldCap = capacity_;
        int* oldS = s_;

        while (capacity_ < needed) {
            capacity_ = capacity_ * 2;
        }

        s_ = new int[capacity_];

        for (int i = 0; i < oldCap; i++) {
            s_[i] = oldS[i];
        }

        delete[] oldS;

    }

public:
    DisjointSets() {
        n_ = 0;
        capacity_ = 8;
        s_ = new int[capacity_];
        
    }

    ~DisjointSets() {
        delete[] s_;
    }

    DisjointSets(const DisjointSets&) = delete;
    DisjointSets& operator=(const DisjointSets&) = delete;

    // new locations appear, each its own zone of size 1.
    void addelements(int num) {
        ensure_capacity(n_ + num);

        for (int i = n_; i < n_ + num; i++) {
            s_[i] = -1; 
        }

        n_ += num;

    }

    // which zone is this location in?
    int find(int i) {
        if (s_[i] < 0) { // i is root
            return i;
        } else {
            s_[i] = find(s_[i]); // stop forgetting assignment variables bruh 
            return s_[i];
        }
    }

    // how many locations are in the zone containing i?
    int size(int i) {
        int size_ = -s_[find(i)];
        return size_;
    }

    // an aisle opens, merging the zones of a and b.
    // union by size
    void setunion(int a, int b) {
        int root1 = find(a);
        int root2 = find(b);
        int totalSize = s_[root1] + s_[root2];

        if (root1 == root2) {
            return;
        }

        if (s_[root1] > s_[root2]) {
            s_[root1] = root2; 
            s_[root2] = totalSize;
        } else {
            s_[root2] = root1;
            s_[root1] = totalSize;
        }
    }

    // are these two locations in the same zone?
    bool same_set(int a, int b) {
        int root1 = find(a);
        int root2 = find(b);

        return root1 == root2;
    }

    int num_elements() const { return n_; }
};