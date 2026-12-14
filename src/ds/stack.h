#pragma once
#include "linked_list.h"

template <typename T>
class Stack {
private:
    LinkedList<T> items;

public:
    void push(const T& value) { }
    void pop() { }
    T& top() { }
    int size() const { }
    bool empty() const { }
};