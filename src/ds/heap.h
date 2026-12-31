#pragma once

template <typename T>
class Heap {
private:
    T* data_; // array of tasks, stored as a complete tree in an array
    int size_; // how many tasks are waiting
    int capacity_; // how many slots data_ has

    void sift_up(int i) {
        while (i > 0 && data_[i] < data_[(i-1)/2]) {
            T temp = data_[i];
            data_[i] = data_[(i-1)/2];
            data_[(i-1)/2] = temp;
            i = (i-1)/2; // dont forget
        }
    }

    bool hasAChild(int i) {
        return 2*i + 1 < size_;
    }
    
    bool hasARightChild(int i) {
        return 2*i + 2 < size_;
    }

    int minChild(int i) {
        if (hasARightChild(i)) {
            if (data_[2*i + 1] < data_[2*i + 2]) {
                return 2*i + 1;
            } else {
                return 2*i + 2;
            }
        } else if (hasAChild(i)) {
            return 2*i + 1;
        } else {
            return i;
        }
    }

    void sift_down(int i) { 
        if (hasAChild(i)) {
            int minChildIndex = minChild(i);
            if (data_[minChildIndex] < data_[i]) {
                T temp = data_[i];
                data_[i] = data_[minChildIndex];
                data_[minChildIndex] = temp;

                sift_down(minChildIndex);
            }
        }

    }

    void build(const T* items, int n) {
        while (capacity_ < n) {
            grow();
        }

        for (int i = 0; i < n; i++) {
            data_[i] = items[i];
        }

        size_ = n;
        
        for (int i = (n-1)/2; i >=0; i--) {
            sift_down(i);
        }
        
    }

    // The queue is full, so make room for more orders.
    void grow() {
        int oldCapacity = capacity_;
        T * oldData = data_;

        capacity_ = capacity_ * 2;
        data_ = new T[capacity_];

        for (int i = 0; i < oldCapacity; i++) {
            data_[i] = oldData[i];
        }

        delete[] oldData;

    }

public:
    Heap() {
        size_ = 0;
        capacity_ = 8;
        data_ = new T[capacity_];
    }
    ~Heap() {
        delete[] data_;
    }
    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;

    // A new order arrives.
    void push(const T& item) {
        if (size_ >= capacity_) {
            grow();
        }

        data_[size_] = item;
        sift_up(size_);
        size_++;
    }


    // Dispatch the most urgent order: remove it and return it.
    T pop() {
        T root = top();
        data_[0] = data_[size_ - 1];
        size_--;
        sift_down(0);
        return root; 
    }

    // Look at the most urgent order without removing it.
    const T& top() const {
        return data_[0];
    }

    int size() const {
        return size_; 
    }
    bool empty() const {
        return size_ == 0; 
    }

    inline void heapsort(T * a, int n) {
        Heap<T> h;
        h.build(a, n);
        for (int k = 0; k < n; k++) {
            a[k] = h.pop();
        }
    }
};