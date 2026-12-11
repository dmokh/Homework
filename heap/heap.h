#ifndef HEAP_H
#define HEAP_H
#include <vector>
#include <iostream>

template <typename T>
class Heap {
private:
    std::vector<T> heap;

    void push(T x);

    T pop();

    void print(int i, int cnt = 0);

public:
    Heap();

    ~Heap();

    Heap(std::vector<T> & a);

    void Push(T x);

    T Pop();

    T top();

    int size();

    bool is_empty();

    void Print();

};

#include "heap_r.h"

#endif