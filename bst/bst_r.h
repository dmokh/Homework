#ifndef BST_R_H
#define BST_R_H
#include "bst.h"

template <typename T>
Node<T>::Node() : value(), l(nullptr), r(nullptr), par(nullptr) {
};

template <typename T>
Node<T>::Node(T _value) : l(nullptr), r(nullptr), par(nullptr), value(_value) {
}; 

template <typename T>
bool Node<T>::operator<(Node oth) {
        return value < oth.value;
} 

template <typename T>
bool Node<T>::operator>(Node oth) {
    return value > oth.value;
}

template <typename T>
bool Node<T>::operator==(Node oth) {
    return value == oth.value;
}

template <typename T>
Node<T>* Node<T>::insert(T data) {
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

template <typename T>
Node<T>* Node<T>::find(T data) {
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

template <typename T>
void Node<T>::print() {
    if (l) l->print();
    std::cout << value << ' ';
    if (r) r->print();
}

template <typename T>
BinarySearchTree<T>::BinarySearchTree() : root(nullptr) {
};

template <typename T>
void BinarySearchTree<T>::insert(T data) {
    if (!root) {
        root = new Node(data);
        sz++;
        return;
    }
    sz += (bool)root->insert(data);
}

template <typename T>
T BinarySearchTree<T>::find(T data) {
    Node<T>* cur = root;
    while (cur->value != data) {
        if (cur->value < data) {
            cur = cur->r;
        } else {
            cur = cur->l;
        }
    }
    return cur->value;
}

template <typename T>
void BinarySearchTree<T>::erase(T data) {
    if (!root) {
        throw std::range_error("Error: attempt to erase from empty tree");
        return;
    }
    Node<T>* node = root->find(data);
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
                Node<T>* New = node->r->insert(node->l->r->value);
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

template <typename T>
bool BinarySearchTree<T>::contains(T data) {
    if (!root) {
        return false;
    }
    return root->find(data);
}

template <typename T>
void BinarySearchTree<T>::print() {
    if (root) root->print();
}

template <typename T>
bool BinarySearchTree<T>::empty() {
    return !root;
}

template <typename T>
int BinarySearchTree<T>::size() {
    return sz;
}


#endif