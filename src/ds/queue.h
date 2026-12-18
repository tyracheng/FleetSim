#pragma once
#include "linked_list.h"

template <typename T>
class Queue {
    private:
        LinkedList<T> items;
    
    public:
        void enqueue(const T& value) {
            items.push_back(value);
        }

        void dequeue() {
            
            items.pop_front();
        }

        T& front() {
            return items.front();
        }

        int size() const {
            return items.size();
        }

        bool empty() const {
            return items.empty();
        }
};