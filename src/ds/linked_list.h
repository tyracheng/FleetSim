#pragma once
#include <cassert>

template<typename T>
class LinkedList {
    private:
        struct Node {
            T data;
            Node * next;
        };

        Node * head;
        Node * tail;
        int size_;

    public:
        LinkedList() {
            head = nullptr;
            tail = nullptr;
            size_ = 0;
        }

        ~LinkedList() {
            clear();
        }

        LinkedList(const LinkedList& originalList) { // copy 
            head = nullptr;
            tail = nullptr; 
            size_ = 0;

            Node * other = originalList.head;
            while (other != nullptr) {
                push_back(other->data);
                other = other->next; 
            }
        }

        LinkedList& operator = (const LinkedList& originalList) {
            if (this == &originalList) {
                return * this;
            }

            this->clear();
            Node * other = originalList.head;
            while (other != nullptr) {
                this->push_back(other->data);
                other = other->next;
            }

            return * this;
        }

        void push_back(const T& value) { 
            Node * newNode = new Node{value, nullptr}; // 

            if (empty() && size() == 0) {
                head = newNode;
                tail = newNode;
            } else if (!empty() && size() >= 1) {
                tail->next = newNode;
                tail = newNode;
            }

            size_++;
        }

        void push_front(const T& value) {
            Node * newNode = new Node{value, nullptr};

            if (empty() && size() == 0) {
                head = newNode;
                tail = newNode;
            } else {
                newNode->next = head;
                head = newNode; 
            }
                
            size_++;
        }

        void pop_front() {
            if (empty()) {
                return;
            } else if (size() == 1) { // forgot base case oops lolll 
                Node * curr = head;
                delete curr;
                head = nullptr;
                tail = nullptr;
            } else {
                Node * curr = head;
                head = curr->next;
                delete curr;
                curr = head; 
            }

            size_--;
        }

        T& front() {
            assert(!empty());
            return head->data;
        }

        int size() const {
            return size_;
        }

        bool empty() const {
            return size_ == 0;
        }

        void clear() {
            Node * curr = head;

            while (curr != nullptr) {
                Node * temp = curr->next; // fixed common mistake of temp = curr. 
                delete curr;
                curr = temp; 
                head = curr;
            }

            head = nullptr;
            tail = nullptr;
            size_ = 0;
        }
};


// doubly linked list
// if (curr == head) {
//     head = curr->next;
//     if (head != nullptr) {
//         head->prev = nullptr;
//     } 
// } else {
//     curr->prev->next = curr->next;
// }

// if (curr == tail) {
//     tail = curr->prev;
//     if (tail != nullptr) {
//         tail->next = nullptr;
//     }
// } else {
//     curr->next->prev = curr->prev;
// }

// delete curr; 