#ifndef HEAP_R_H
#define HEAP_R_H

#include "heap.h"

/*
Файл реализации не .cpp, а .h, потому как файл heap.h я сделал шаблонным,
и теперь реализовать его можно только в .h файле, который я инклюдирую в сам heap.h
*/

template <typename T>
void Heap<T>::push(T x) {
    heap.push_back(x);
    int i = (int)heap.size()-1;
    while (i / 2 >= 1 && heap[i/2] < heap[i]) {
        std::swap(heap[i/2], heap[i]);
        i /= 2;
    }
}

template <typename T>
T Heap<T>::pop() {
    if (this->is_empty()) {
        throw std::out_of_range("Heap is empty");
    }
    T x = heap[1];
    std::swap(heap[1], heap.back());
    heap.pop_back();
    int i = 1;
    while ((2 * i < (int)heap.size() && heap[i] < heap[i*2]) || (2 * i + 1 < (int)heap.size() && heap[i] < heap[i*2+1])) {
        if (2 * i + 1 < (int)heap.size() && heap[i] < heap[2 * i] && heap[i] < heap[2 * i + 1]) {
            if (heap[2 * i + 1] > heap[2 * i]) {
                std::swap(heap[i], heap[2 * i + 1]);
                i = 2 * i + 1;
            } else {
                std::swap(heap[i], heap[2 * i]);
                i = 2 * i;
            }
        } else if (2 * i + 1 < (int)heap.size() && heap[i] < heap[2 * i + 1]) {
            std::swap(heap[i], heap[2 * i + 1]);
            i = 2 * i + 1;
        } else {
            std::swap(heap[i], heap[2 * i]);
            i = 2 * i;
        }
    }
    return x;
}

    
template <typename T>
void Heap<T>::print(int i, int cnt) {
    for (int i = 0; i < cnt; i++) std::cout << ' ';
    std::cout << heap[i] << '\n';
    
    if (2 * i < (int)heap.size()) {
        for (int i = 0; i < cnt; i++) std::cout << ' ';
        std::cout << "L:\n";
        print(2 * i, cnt+1);
    }
    
    if (2 * i + 1 < (int)heap.size()) {
        for (int i = 0; i < cnt; i++) std::cout << ' ';
        std::cout << "R:\n";
        print(2 * i + 1, cnt+1);
    }
}

template <typename T>
Heap<T>::Heap() : heap(1, T()) {};

template <typename T>
Heap<T>::~Heap() {};

template <typename T>
Heap<T>::Heap(std::vector<T> & a) : heap(1, T()) {
    for (int & x : a) Push(x);
}

template <typename T>
void Heap<T>::Push(T x) {
    push(x);
}

template <typename T>
T Heap<T>::Pop() {
    if (heap.size() >= 2) {
        return pop();
    } else {
        std::cout << "Error: attempt to pop in empty heap\n";
        return T();
    }
}

template <typename T>
T Heap<T>::top() {
    if (heap.size() >= 2) {
        return heap[1];
    } else {
        std::cout << "Error: attempt to get top in empty heap\n";
        return T();
    }
}

template <typename T>
int Heap<T>::size() {
    return (int)heap.size()-1;
}

template <typename T>
bool Heap<T>::is_empty() {
    return heap.size() == 1;
}

template <typename T>
void Heap<T>::Print() {
    if (heap.size() >= 2) {
        print(1);
    }
}

#endif