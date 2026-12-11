#ifndef BST_H
#define BST_H
#include <iostream>

class Node {
public:
    int value;

    Node *l, *r, *par;

    Node();

    ~Node();

    Node(int _value);

    Node* insert(int data);

    Node* find(int data);

    void print();
};

class BinarySearchTree {
private:
    int sz = 0;
public:
    Node* root;

    BinarySearchTree();
    
    ~BinarySearchTree();

    void insert(int data);

    void erase(int data);

    bool contains(int data);
    
    void print();

    bool empty();

    int size();
};

#endif