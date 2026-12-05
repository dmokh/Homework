#ifndef BST_H
#define BST_H
#include <iostream>

template<typename T>
class Node {
public:
    T value;

    Node<T> *l, *r, *par;

    Node();

    Node(T _value);

    Node<T>* insert(T data);

    Node<T>* find(T data);

    void print();

    bool operator<(Node<T> oth);

    bool operator>(Node<T> oth);

    bool operator==(Node<T> oth);
};

template<typename T>
class BinarySearchTree {
private:
    int sz = 0;
public:
    Node<T>* root;

    BinarySearchTree();
    
    void insert(T data);

    void erase(T data);

    bool contains(T data);

    T find(T data);
    
    void print();

    bool empty();

    int size();
};

#include "bst_r.h"

#endif