#pragma once
#include "linked_list.h"

template <typename T>
class Stack {
private:
    LinkedList<T> items;

public:
    void push(const T& value) {
        items.push_front(value); //
    }

    void pop() { 
        items.pop_front();
    }

    T& top() { 
        return items.front();
    }

    int size() const { 
        return items.size();
    }

    bool empty() const { 
        return items.empty();
    }
};