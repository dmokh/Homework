#ifndef UNORDERED_MAP_R_H
#define UNORDERED_MAP_R_H

#include "unordered_map.h"
#include <iostream>

template <typename K, typename V>
int unordered_map<K, V>::hash(K key) {
    return key % _M;
}   

template <typename K, typename V>
unordered_map<K, V>::unordered_map() {
    _index = new int[_table_size];
    _sz = 0;
}

template <typename K, typename V>
unordered_map<K, V>::~unordered_map() {
    delete _index;
}

template <typename K, typename V>
void unordered_map<K, V>::push(K key, V value) {
    int hsh = hash(key);
    if (_index[hsh]) {
        throw std::out_of_range("Pushing element already contains in map");
        return;
    }
    _sz++;
    if (_deleted.size()) {
        _table[_deleted.back()-1] = value;
        _index[key] = _deleted.back();
        _deleted.pop_back();
    } else {
        _table.push_back(value);
        _index[key] = _table.size();
    }
}

template <typename K, typename V>
V unordered_map<K, V>::get(K key) {
    int hsh = hash(key);
    if (!_index[hsh]) {
        throw std::out_of_range("Try to get element not contained in map");
        return V();
    }
    return _table[_index[hsh]-1];
}

template <typename K, typename V>
V unordered_map<K, V>::pop(K key) {
    int hsh = hash(key);
    if (!_index[hsh]) {
        throw std::out_of_range("Try to pop element not contained in map");
        return V();
    }
    _sz--;
    _deleted.push_back(_index[hsh]);
    V value = _table[_index[hsh]-1];
    _index[hsh] = 0;
    return value;
}

template <typename K, typename V>
void unordered_map<K, V>::change(K key, V value) {
    int hsh = hash(key);
    if (!_index[hsh]) {
        throw std::out_of_range("Try to change element not contained in map");
        return;
    }
    _table[_index[hsh]-1] = value; 
}

template <typename K, typename V>
bool unordered_map<K, V>::contains(K Key) {
    return _index[hash(Key)];
}

template <typename K, typename V>
void unordered_map<K, V>::clear() {
    delete _index;
    _index = new int[_table_size];
    _table.clear();
}

template <typename K, typename V>
int unordered_map<K, V>::size() {
    return _sz;
}



#endif