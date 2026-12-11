#include "bst.h"

Node::Node() : value(0), l(nullptr), r(nullptr), par(nullptr) {

};

Node::Node(int _value) : l(nullptr), r(nullptr), par(nullptr), value(_value) {

}; 

Node::~Node() {
    
}

Node* Node::insert(int data) {
    if (value == data) return nullptr;
    if (value > data) {
        if (l) {
            return l->insert(data);
        } else {
            l = new Node(data);
            l->par = this;
            return l;
        }
    } else {
        if (r) {
            return r->insert(data);
        } else {
            r = new Node(data);
            r->par = this;
            return r;
        }
    }
}

Node* Node::find(int data) {
    if (value == data) {
        return this;
    }
    if (value > data) {
        if (!l) return nullptr;
        return l->find(data);
    } else {
        if (!r) return nullptr;
        return r->find(data);
    }
}

void Node::print() {
    if (l) l->print();
    std::cout << value << ' ';
    if (r) r->print();
}

BinarySearchTree::BinarySearchTree() : root(nullptr) {

};

BinarySearchTree::~BinarySearchTree() {
    delete root;
}

void BinarySearchTree::insert(int data) {
    if (!root) {
        root = new Node(data);
        sz++;
        return;
    }
    sz += (bool)root->insert(data);
}

void BinarySearchTree::erase(int data) {
    if (!root) {
        throw std::range_error("Error: attempt to erase from empty tree");
        return;
    }
    Node* node = root->find(data);
    if (!node) {
        throw std::invalid_argument("Error: attempt to erase non-exsist element");
        return;
    }
    sz--;
    if (node->l) {
        if (node != root) {
            if (node->par->l == node) {
                node->par->l = node->l;
                node->l->par = node->par;
            } else {
                node->par->r = node->l;
                node->l->par = node->par;
            }
        } else {
            root = node->l;
            node->l->par = nullptr;
        }
        if (node->r) {
            if (node->l->r) {
                Node* New = node->r->insert(node->l->r->value);
                New->l = node->l->r->l;
                if (node->l->r->l) node->l->r->l->par = New;
                New->r = node->l->r->r;
                if (node->l->r->r) node->l->r->r->par = New;
                delete node->l->r;
            }
            node->l->r = node->r;
            if (node->r) {
                node->r->par = node->l;
            }
        } 
    } else if (node->r) {
        if (node != root) {
                if (node->par->l == node) {
                node->par->l = node->r;
                node->r->par = node->par;
            } else {
                node->par->r = node->r;
                node->r->par = node->par;
            }
        } else {
            root = node->r;
            node->r->par = nullptr;
        }
    } else {
        if (node != root) {
            if (node->par->l == node) {
                node->par->l = nullptr;
            } else {
                node->par->r = nullptr;
            }
        } else {
            root = nullptr;
        }
    }
    delete node;
}

bool BinarySearchTree::contains(int data) {
    if (!root) {
        return false;
    }
    return root->find(data);
}

void BinarySearchTree::print() {
    if (root) root->print();
}

bool BinarySearchTree::empty() {
    return !root;
}

int BinarySearchTree::size() {
    return sz;
}
