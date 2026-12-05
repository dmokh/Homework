#ifndef UNORDERED_MAP_R_H
#define UNORDERED_MAP_R_H

#include "unordered_map.h"
#include <iostream>

template <typename K, typename V>
int unordered_map<K, V>::hash(K key) {
    int hash = 0;
    int p = 31, pwr = 1;
    for (int i = 0; i < int(key.size()); i++) {
        hash = (hash + key[i] * pwr) % bucket_count;
        pwr = (p * pwr) % bucket_count;
    }
    return hash;
}   

template <typename K, typename V>
unordered_map<K, V>::unordered_map() {
    _sz = 0;
    tree_state = false;
    table.resize(bucket_count);
}

template<typename K, typename V>
double unordered_map<K, V>::load_factor() {
    return _sz * 1.0 / bucket_count;
}

template <typename K, typename V>
unordered_map<K, V>::~unordered_map() {
}

template <typename K, typename V>
void unordered_map<K, V>::build_tree() {
    for (int hsh = 0; hsh < bucket_count; hsh++) {
        if (!table[hsh].empty()) {
            tree.insert({hsh, table[hsh]});
        }
    } 
    table.clear();
    tree_state = true;
}

template <typename K, typename V>
void unordered_map<K, V>::build_list() {
    table.assign(bucket_count, std::vector<std::pair<K, V>>());
    while (tree.size()) {
        for (auto & [k, v] : tree.root->value.value) {
            table[hash(k)].push_back({k, v});
        }
        tree.erase(tree.root->value);
    }
    tree_state = false;
}

template <typename K, typename V>
void unordered_map<K, V>::rehash() {
    bucket_count *= 2;
    if (tree_state) {
        build_list();
        if (bucket_count > 8) {
            build_tree();
        }
    }
}

template <typename K, typename V>
void unordered_map<K, V>::push(K key, V value) {
    int hsh = hash(key);
    _sz++;
    if (_sz > 8 && !tree_state) {
        tree_state = true;
        build_tree();
    }
    if (load_factor() > 1.0) {
        rehash();
        hsh = hash(key);
    }
    if (!tree_state) {
        for (auto & [k, value] : table[hsh]) {
            if (k == key) {
                throw std::invalid_argument("Try to push key that is already in map");
                return;
            }
        }
        table[hsh].emplace_back(key, value);
        return;
    }
    if (tree_state && tree.contains(node{hsh, std::vector<std::pair<K, V>>()})) {
        auto values = tree.find(node{hsh, std::vector<std::pair<K, V>>()}).value;
        for (auto & [k, value] : tree.find(node{hsh, std::vector<std::pair<K, V>>()}).value) {
            if (k == key) {
                throw std::invalid_argument("Try to push key that is already in map");
                return;
            }
        }
        values.emplace_back(key, value);
        tree.erase({hsh, std::vector<std::pair<K, V>>()});
        tree.insert({hsh, values});
        return;
    }
    
    
    if (tree_state) {
        tree.insert({hsh, std::vector<std::pair<K, V>>{{key, value}}});
    }
}

template <typename K, typename V>
V unordered_map<K, V>::get(K key) {
    int hsh = hash(key);
    if (!tree_state && table[hsh].empty()) {
        throw std::out_of_range("Try to get key not contained in map");
        return V();
    }
    if (tree_state && !tree.contains({hsh, std::vector<std::pair<K, V>>()})) {
        throw std::out_of_range("Try to get key not contained in map");
        return V();
    }
    if (!tree_state) {
        for (auto [k, value] : table[hsh]) {
            if (k == key) {
                return value;
            }
        }
    } else {
        for (auto [k, value] : tree.find({hsh, std::vector<std::pair<K, V>>()}).value) {
            if (k == key) {
                return value;
            }
        }
    }
    return V();
}

template <typename K, typename V>
V unordered_map<K, V>::pop(K key) {
    int hsh = hash(key);
    if (!tree_state && table[hsh].empty()) {
        throw std::out_of_range("Try to pop key not contained in map");
        return V();
    }
    if (tree_state && !tree.contains({hsh, std::vector<std::pair<K, V>>()})) {
        throw std::out_of_range("Try to pop key not contained in map");
        return V();
    }
    _sz--;
    if (_sz < 6 && tree_state) {
        build_list();
    }
    if (!tree_state) {
        std::vector<std::pair<K, V>> values;
        V v;
        for (auto & [k, value] : table[hsh]) {
            if (k == key) {
                v = value; 
            } else {
                values.emplace_back(k, value);
            }
        }
        table[hsh] = values;
        return v;
    } else {
        std::vector<std::pair<K, V>> values;
        V v;
        for (auto & [k, value] : tree.find({hsh, std::vector<std::pair<K, V>>()}).value) {
            if (k == key) {
                v = value; 
            } else {
                values.emplace_back(k, value);
            }
        }
        tree.erase({hsh, std::vector<std::pair<K, V>>()});
        tree.insert({hsh, values});
        return v;
    }
    
}

template <typename K, typename V>
void unordered_map<K, V>::change(K key, V value) {
    int hsh = hash(key);
    if (!tree_state && table[hsh].empty()) {
        throw std::out_of_range("Try to change key not contained in map");
        return;
    }
    if (tree_state && !tree.contains({hsh, std::vector<std::pair<K, V>>()})) {
        throw std::out_of_range("Try to change key not contained in map");
        return;
    }
    if (!tree_state) {
        for (auto & [k, v] : table[hsh]) {
            if (k == key) {
                v = value;
            }
        }
    } else {
        auto values = tree.find({hsh, std::vector<std::pair<K, V>>()}).value;
        for (auto & [k, v] : values) {
            if (k == key) {
                v = value;
            }
        }
        tree.erase({hsh, std::vector<std::pair<K, V>>()});
        tree.insert({hsh, values});
    }
}

template <typename K, typename V>
bool unordered_map<K, V>::contains(K key) {
    int hsh = hash(key);
    if (!tree_state) {
        for (auto & [k, v] : table[hsh]) {
            if (k == key) return true;
        }
    } else {
        if (!tree.contains({hsh, std::vector<std::pair<K, V>>()})) return false;
        for (auto & [k, v] : tree.find({hsh, std::vector<std::pair<K, V>>()}).value) {
            if (k == key) return true;
        }
    }
    return false;
}

template <typename K, typename V>
void unordered_map<K, V>::clear() {
    if (tree_state) {
        while (tree.size()) {
            tree.erase(tree.root->value);
        }
    } else {
        for (int hsh = 0; hsh < bucket_count; hsh++) {
            table[hsh].clear();
        }
    }
    _sz = 0;
}

template <typename K, typename V>
int unordered_map<K, V>::size() {
    return _sz;
}


#endif