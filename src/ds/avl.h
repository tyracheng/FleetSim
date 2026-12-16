#pragma once
#include "linked_list.h"

template<typename T>
class AVL {
private:
    struct Node {
        T key; 
        Node * left;
        Node * right;
        int height_;
    };
    
    Node * root;
    int size_; 

public:
    AVL() {
        root = nullptr;
        size_ = 0;
    }
    ~AVL() {
        destroy(root);
    }
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    void insert(const T& key) { 
        root = insert_helper(root, key);
    }

    Node* insert_helper(Node* node, const T& data) {
        if (node == nullptr) {
            Node * newNode = new Node{data, nullptr, nullptr, 1};
            size_++;
            return newNode;
        }

        if (data < node->key) {
            node->left = insert_helper(node->left, data);
        } else if (data > node->key) {
            node->right = insert_helper(node->right, data);
        }

        update_height(node);
        rebalance(node);

        return node;

    }

    bool contains(const T& key) const { 
        return contains_helper(root, key);
    }

    bool contains_helper(const Node* node, const T& data) const { 
        if (node == nullptr) {
            return false;
        } 

        if (node->key == data) { 
            return true;
        } else {
            if (data < node->key) {
                return contains_helper(node->left, data);
            } else if (data > node->key) {
                return contains_helper(node->right, data);
            } 
        }
        
        return false; 
    }


    int height() const { 
        return node_height(root);  
    }

    int size() const { 
        return size_; 
    }

    bool empty() const { 
        return root == nullptr; 
    }

    void in_order(LinkedList<T>& out) const { 
        in_order_helper(root, out); 
    }
    
    void in_order_helper(const Node* node, LinkedList<T>& out) const { 
        if (node == nullptr) {
            return;
        }
        in_order_helper(node->left, out);
        out.push_back(node->key);
        in_order_helper(node->right, out);
    }

    void destroy(Node* node) { 
        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);

        delete node; 
    }


    int node_height(const Node* node) const {
        if (node == nullptr) {
            return 0;
        }

        return node->height_;
    }

    void update_height(Node* node) {
        if (node == nullptr) {
            return;
        }

        if (node_height(node->left) > node_height(node->right)) {
            node->height_ = 1+ node_height(node->left);
        } else {
            node->height_ = 1 + node_height(node->right);
        }
    }

    int balance(const Node* node) const {
        return node_height(node->right) - node_height(node->left);
    }

    void rotate_right(Node*& node) {
        Node * s = node->left;
        node->left = s->right;
        s->right = node;
        node = s;
        update_height(node->left);
        update_height(node);
    }

    void rotate_left(Node*& node) {
        Node * t = node->right;
        node->right = t->left;
        t->left = node;
        node = t;
        update_height(node->right);
        update_height(node);
    }

    void rebalance(Node*& node) {
        if (node == nullptr) {
            return;
        }

        if (balance(node) == 2) {
            if (balance(node->right) >= 0) { // if conditions cover every possible value of the child's balance (-1, 0 and +1)
                rotate_left(node);
            } else {
                rotate_right(node->right);
                rotate_left(node);
            }
        } else if (balance(node) == -2) {
            if (balance(node->left) <= 0) {
                rotate_right(node);
            } else {
                rotate_left(node->left);
                rotate_right(node);
            }
        } else {
            update_height(node);
        }
    }
        
};