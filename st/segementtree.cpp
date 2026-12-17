#include "segmenttree.h"


node::node() : value(-1), l(nullptr), r(nullptr), lazy(0) {

}

node::node(std::pair<int, int> _value) : value(-1), l(nullptr), r(nullptr), lazy(0) {

}

node::node(std::pair<int, int> _value, node * _l, node * _r) : value(-1), l(_l), r(_r), lazy(0) {

};

int node::get_value() {
    return value;
}

void node::set_value(int x) {
    value = x;
}

node* node::get_l() {
    return l;
}

void node::set_l(node* x) {
    l = x;
}

node* node::get_r() {
    return r;
}

void node::set_r(node* x) {
    r = x;
}

int node::get_lazy() {
    return lazy;
}

void node::set_lazy(int x) {
    lazy = x;
}


void SegmentTree::build(node *nd, int l, int r, std::vector<int> & a) {
    if (l + 1 == r) {
        nd->set_value(a[l]);
        nd->set_l(nullptr);
        nd->set_r(nullptr);
    } else {
        nd->set_l(new node());
        nd->set_r(new node());
        build(nd->get_l(), l, (l + r) / 2 , a);
        build(nd->get_r(), (l + r) / 2, r, a);
        nd->set_value(std::max(nd->get_l()->get_value(), nd->get_r()->get_value()));
    }
}

void SegmentTree::push(node *nd, int l, int r) {
    if (l + 1 == r || !nd->get_lazy()) return;
    nd->get_l()->set_lazy(nd->get_l()->get_lazy() + nd->get_lazy());
    nd->get_r()->set_lazy(nd->get_r()->get_lazy() + nd->get_lazy());
    nd->get_l()->set_value(nd->get_l()->get_value() + nd->get_lazy()); 
    nd->get_r()->set_value(nd->get_r()->get_value() + nd->get_lazy()); 
    nd->set_lazy(0);
}

int SegmentTree::get(node *nd, int l, int r, int i) {
    push(nd, l, r);
    if (i < l || i >= r) return MIN_INF;
    if (l+1 == r) {
        return nd->get_value();
    }
    if (i < (l + r) / 2) {
        return get(nd->get_l(), l, (l + r) / 2, i);
    } else {
        return get(nd->get_r(), (l + r) / 2, r, i);
    }
}

void SegmentTree::change(node *nd, int l, int r, int lq, int rq, int x) {
    push(nd, l, r);
    if (l >= rq || r <= lq) return;
    if (l >= lq && r <= rq) {
        nd->set_value(nd->get_value()+x);
        nd->set_lazy(x);
        return;
    }
    change(nd->get_l(), l, (l + r) / 2, lq, rq, x);
    change(nd->get_r(), (l + r) / 2, r, lq, rq, x);
    nd->set_value(std::max(nd->get_l()->get_value(), nd->get_r()->get_value()));
}


SegmentTree::SegmentTree(std::vector<int> & _a) {
    root = new node();
    n = _a.size();
    a = _a;
    build(root, 0, n, _a);
}

int SegmentTree::get(int i) {
    if (i >= n || i < 0) {
        throw std::out_of_range("Index is invalid");
    }
    return get(root, 0, n, i);
}

void SegmentTree::change(int lq, int rq, int x) {
    if (lq < 0 || rq < 0 || lq >= n || rq > n) {
        throw std::out_of_range("Index is invalid");
    }
    change(root, 0, n, lq, rq, x);
}