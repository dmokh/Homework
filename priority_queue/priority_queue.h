#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H
#include "../heap/heap.h"
#include <iostream>

/*
Для написания приоритетной очереди я выбрал кучу на парах (приоритет, значение)
с сортировкой по значению, потому что она позволяет вставлять или вытаскивать элемент в любую свою часть
за log асимптотику, и осуществляет все функции приоритетной очереди
*/


template <typename T>
struct Item {
    T value;
    int prior;

    Item();
    
    Item(T _value, int _prior);

    ~Item();

    bool operator<(Item & other);

    bool operator>(Item & other);

    bool operator==(Item & other);

};



template <typename T>
class PriorityQueue {
private:
    Heap<Item<T>> heap;

public:

    PriorityQueue();

    ~PriorityQueue();

    int size();
    
    bool empty();
    
    T find_max();
    
    void push(T value, int prior);

    T pop();

    void merge(PriorityQueue<T> b);

};

#include "priority_queue_r.h"


#endif