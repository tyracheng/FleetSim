#pragma once
#include "linked_list.h"

template <typename T>
class BST {
private:
    struct Node {
        T key;
        Node* left;
        Node* right;
    };
    Node* root;
    int size_;

public:
    BST() { }
    ~BST() { }
    BST(const BST&) = delete;              // no copying for now
    BST& operator=(const BST&) = delete;   // no assigning for now

    void insert(const T& key) { }
    bool contains(const T& key) const { }
    int height() const { }
    int size() const { }
    bool empty() const { }
    void remove(const T& key) { }
};