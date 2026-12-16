#pragma once
#include "linked_list.h"
// rewrite EVERYTHING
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
    BST() { 
        root = nullptr;
        size_ = 0;
    }
    ~BST() {
        destroy(root);
    }
    BST(const BST&) = delete;              // no copying for now
    BST& operator=(const BST&) = delete;   // no assigning for now

    void insert(const T& key) {
        root = insert_helper(root, key);
    }

    Node* insert_helper(Node* node, const T& data) { // 
        if (node == nullptr) { // stop forgetting base cases
            Node * newNode = new Node{data, nullptr, nullptr};
            size_++;
            return newNode;
        }
        
        if (data < node->key) {
            node->left = insert_helper(node->left, data);
        } else if (data > node->key ){
            node->right = insert_helper(node->right, data);
        } 
        
        return node;

    } 

    bool contains_helper(Node* node, const T& data) const {
        if (node == nullptr) {
            return false; 
        }

        if (node->key == data) {
            return true;
        } else {
            if (data < node->key) {
                return contains_helper(node->left, data); 
            } else {
                return contains_helper(node->right, data);
            }
            
        }
        return false; 
    }

    bool contains(const T& key) const {
        return contains_helper(root, key);
    }

    int height_helper(Node* node, int height) const {
        if (node == nullptr) {
            return height;
        } else {
            int left_height = height_helper(node->left, height + 1);
            int right_height = height_helper(node->right, height + 1);
            return left_height > right_height ? left_height : right_height;
        }
    }

    int height() const { 
        return height_helper(root, 0);
    }
    int size() const {
        return size_;
    }

    bool empty() const {
        return root == nullptr; 
    }

    void zeroOneChildRemove(Node *& node) {
        Node * temp = node;
        if (node->right == nullptr) {
            node = node->left; // REASSIGNMENT 
        } else {
            node = node->right;
        }
        size_--;

        delete temp; 
        temp = nullptr;
    }

    void twoChildrenRemove(Node *& node) {
        Node * replacement = rightMost(node->left);
        node->key = replacement->key;
        remove_helper(node->left, node->key); // 
    }

    Node * rightMost(Node * node) {
        if (node->right == nullptr) {
            return node;
        } else {
            return rightMost(node->right);
        }
    }

    void remove_helper(Node*& node, const T& data) {
        if (node == nullptr) {
            return;
        } else if (data < node->key) {
            remove_helper(node->left, data); 
        } else if (data > node->key) {
            remove_helper(node->right, data); 
        } else {
            if (node->right != nullptr && node->left != nullptr) {
                twoChildrenRemove(node);
            } else {
                zeroOneChildRemove(node);
            }
        }
        
    }

    void remove(const T& key) {
        remove_helper(root, key);
    }

    void in_order_helper(const Node * node, LinkedList<T>& out) const {
        if (node == nullptr) {
            return;
        }
        in_order_helper(node->left, out);
        out.push_back(node->key);
        in_order_helper(node->right, out);
    }

    void in_order(LinkedList<T>& out) const { // sort the orders based on their deadline 
        // You hand it an empty list, and it fills that list in.
        // traverse tree in order, so its left, root, right
        in_order_helper(root, out);
    }

    void pre_order_helper(const Node * node, LinkedList<T>& out) const {
        if (node == nullptr) {
            return;
        }
        out.push_back(node->key);
        pre_order_helper(node->left, out);
        pre_order_helper(node->right, out);
    }

    void pre_order(LinkedList<T>& out) const {
        pre_order_helper(root, out);
    }

    void post_order_helper(const Node * node, LinkedList<T>& out) const {
        if (node == nullptr) {
            return;
        }
        post_order_helper(node->left, out);
        post_order_helper(node->right, out);
        out.push_back(node->key);
    }

    void post_order(LinkedList<T>& out) const {
        post_order_helper(root, out);
    }


    void destroy(Node * node) { // kill the whole tree in post order
        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);

        delete node;
    }
};