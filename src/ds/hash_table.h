#pragma once

template <typename V>
class HashTable {
private:
    struct Node { 
        int key; 
        V value; 
        Node* next; 
    }; // one registered entry (such as one robot) in a chain
    Node** buckets; // array of chain heads (each starts as nullptr)
    int capacity_; // number of buckets
    int size_; // number of entries stored

    int hash(int key) const { 
        return ((key % capacity_) + capacity_) % capacity_; // handle negative keys
    }

    void resize() { 
        int oldCapacity = capacity_;
        Node** oldBuckets = buckets;

        capacity_ = oldCapacity * 2;
        buckets = new Node*[capacity_];

        for (int i = 0; i < capacity_; i++) { // making the new array
            buckets[i] = nullptr;
        }

        for (int i = 0; i < oldCapacity; i++) {
            Node * curr = oldBuckets[i];
            while (curr != nullptr) { // relinking the nodes to the new array 
                int index = hash(curr->key); 
                Node * next = curr->next;
                curr->next = buckets[index];
                buckets[index] = curr;
                curr = next; 

            }
        }

        delete[] oldBuckets;
    }

public:
    HashTable() { 
        capacity_ = 8;
        size_ = 0;
        buckets = new Node*[capacity_]; 
        for (int i = 0; i < capacity_; i++) {
            buckets[i] = nullptr; 
        }
    }
    ~HashTable() { 
        for (int i = 0; i < capacity_; i++) {
            Node * curr = buckets[i];
            while (curr != nullptr) {
                Node * temp = curr;
                curr = curr->next;
                delete temp;
            }
        }

        delete[] buckets; 
    }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void put(int key, const V& value) { 
        int index = hash(key);

        Node * curr = buckets[index]; 
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value;
                return;
            }
            curr = curr->next;
        }

        Node * toPut = new Node{key, value, buckets[index]};
        buckets[index] = toPut;

        size_++;

        if (load_factor() > 0.8) {
            resize();
        }
    }

    bool get(int key, V& out) const { 
        int index = hash(key);

        Node * curr = buckets[index];
        while (curr != nullptr) {
            if (curr->key == key) {
                out = curr->value;
                return true;
            }
            curr = curr->next;
        }

        return false; 


    }

    bool contains(int key) const { 
        int index = hash(key);

        Node * curr = buckets[index];

        while (curr != nullptr) {
            if (curr->key == key) {
                return true;
            }
            curr = curr->next;
        }

        return false; 
    }


    bool remove(int key) { 
        int index = hash(key);

        Node * curr = buckets[index];

        while (curr != nullptr) {
            if (curr->key == key) {
                Node * temp = curr;
                buckets[index] = curr->next; // remember what buckets is pointing to, not curr = curr->next b/c local
                delete temp;
                size_--;
                return true;
            }

            if (curr->next != nullptr) {
                if (curr->next->key == key) {
                    Node * temp = curr->next;
                    curr->next = temp->next;
                    delete temp;
                    size_--;
                    return true;
                }
            } 
            curr = curr->next;
        }
        return false;
    }

    int size() const { 
        return size_; 
    }
    bool empty() const { 
        return size_ == 0; 
    }
    double load_factor() const { 
        return (double) size_ / capacity_; 
    }
};