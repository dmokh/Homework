#ifndef UNORDERED_MAP_H
#define UNORDERED_MAP_H

#include <vector>
#include "../bst/bst.h"

template <typename K, typename V>
struct node {
    K key;
    V value;
    
    node() :  key(K()), value(V()) {
    };

    node(K _key, V _value) : key(_key), value(_value) {
    };


    bool operator<(node oth) {
        return (key < oth.key);
    }

    bool operator>(node oth) {
        return (key > oth.key);
    }

    bool operator==(node oth) {
        return key == oth.key;
    }

    bool operator!=(node oth) {
        return key != oth.key;
    }
};

template <typename K, typename V>
class unordered_map {
private:
    int bucket_count = 8;

    std::vector<int> deleted;

    std::vector<std::vector<std::pair<K, V>>> table;

    BinarySearchTree<node<int, std::vector<std::pair<K, V>>>> tree;

    void build_tree();

    void build_list();

    void rehash();

    bool tree_state;

    int _sz;

    int hash(K key);

    double load_factor();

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
