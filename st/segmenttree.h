#ifndef ST_H
#define ST_H
#include <iostream>
#include <vector>

class node {
private:
    int value;
    node *l, *r;
    int lazy;
public:
    node();
    node(std::pair<int, int> _value);
    node(std::pair<int, int> _value, node * _l, node * _r);

    int get_value();

    void set_value(int x);

    node* get_l();
    
    void set_l(node* x);

    node* get_r();
    
    void set_r(node* x);

    int get_lazy();

    void set_lazy(int x);
};

class SegmentTree {
private:
    node *root;
    const int MIN_INF = -1e9;
    int n;
    std::vector<int> a;
    
    void build(node *nd, int l, int r, std::vector<int> & a);

    void push(node *nd, int l, int r);

    int get(node *nd, int l, int r, int i);

    void change(node *nd, int l, int r, int lq, int rq, int x);

public:
    SegmentTree(std::vector<int> & _a);

    int get(int i);

    void change(int lq, int rq, int x);
};

#endif