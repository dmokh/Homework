#ifndef UNORDERED_MAP_H
#define UNORDERED_MAP_H

#include <vector>

template <typename K, typename V>
class unordered_map {
private:
    const int _table_size = 1000000;

    const int _P = 239;
    
    const int _M = 999983;

    std::vector<int> _deleted;

    std::vector<V> _table;

    int * _index;

    int _sz;

    int hash(K key);

public:

    unordered_map();
    
    ~unordered_map();

    void push(K key, V value);

    V get(K key);

    V pop(K key);

    void change(K key, V value);

    bool contains(K key);

    void clear();

    int size();


};


#include "unordered_map_r.h"


#endif