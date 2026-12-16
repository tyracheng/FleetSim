#pragma once

template <typename T>
bool check_sorted(const T* arr, int n) { // array and number of items
    // return true if array is in non decreasing order
    if (n == 0 || n == 1) {
        return true;
    } else {
        for (int i = 1; i < n; i++) {
            if (arr[i-1] > arr[i]) {
                return false;
            }
        }
        return true;
    }

}

template <typename T>
void insertion_sort(T* arr, int n) { // rewrite from memory... 
    for (int i = 1; i < n; i++) {
        int j = i; //
        while (j > 0) { //
            if (arr[j] < arr[j-1]) {
                int temp = arr[j];
                arr[j] = arr[j-1];
                arr[j-1] = temp; 
            }
            j--;
        }
    }
}

template <typename T>
void selection_sort(T* arr, int n) {
    for (int i = 0; i < n; i++) {
        int iMin = i;
        for (int j = i; j < n; j++) {
            if (arr[iMin] > arr[j]) {
                iMin = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[iMin];
        arr[iMin] = temp; 
    }
}

template <typename T>
void merge(T* arr, T* temp, int lo, int mid, int hi) { // retype from memory
    int i = lo; //
    int j = mid; //
    int k = 0; //

    while (i < mid && j < hi) { // 
        if (arr[i] <= arr[j]) {
            temp[k] = arr[i];
            i++;
        } else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i < mid) { //
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j < hi) { //
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (int x = 0; x < hi; x++) {
        arr[x] = temp[x]; // copy 
    } 


}

template <typename T> // omfg u suck retype this all from memory
void merge_sort_helper(T* arr, T* tmp, int lo, int hi) { // division portion
    if (hi-lo <= 1) {
        return;
    }

    int mid = lo + (hi-lo)/2;
    merge_sort_helper(arr, tmp, lo, mid);
    merge_sort_helper(arr, tmp, mid, hi);

    merge(arr, tmp, lo, mid, hi);
}

template <typename T>
void merge_sort(T* arr, int n) { 
    if (n <= 1) {
        return;
    }

    T * temp = new T[n]; // 
    merge_sort_helper(arr, temp, 0, n);
    delete[] temp;
}

template <typename T> // omfg u suck, retype from meory 
int partition(T* arr, int lo, int hi) {
    T pivot = arr[lo];
    int leftwall = lo;

    for (int i = lo + 1; i < hi; i++) {
        if (arr[i] < pivot) {
            leftwall++;
            T temp = arr[leftwall];
            arr[leftwall] = arr[i];
            arr[i] = temp;
        }
    }

    arr[lo] = arr[leftwall];
    arr[leftwall] = pivot;
    return leftwall;
}

template <typename T>
void quick_sort_helper(T* arr, int lo, int hi) {
    if (hi - lo <= 1) { 
        return; 
    }

    int p = partition(arr, lo, hi);
    quick_sort_helper(arr, lo, p);
    quick_sort_helper(arr, p + 1, hi);
}

template <typename T>
void quick_sort(T* arr, int n) {
    quick_sort_helper(arr, 0, n);
}