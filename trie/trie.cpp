#include "trie.h"

node::node(char _c) : c(_c), mark(false), par(nullptr) {
    children.assign(26, nullptr);
}

node::node(char _c, bool _mark) : c(_c), mark(_mark), par(nullptr) {
    children.assign(26, nullptr);
}


node::~node() {
    for (node* c : children) {
        delete c;
    }
}

Trie::Trie() {
    root = new node('.');
}

Trie::~Trie() {
    delete root;
};

void Trie::add_string(std::string s) {
    for (char c : s) {
        if (c - 'a' < 0 || 'z' - c < 0) {
            throw std::invalid_argument("string uses not only lower latin symbols");
        }
    }
    node *cur = root;
    int ind = 0;
    while (ind < (int)s.size() && cur->children[s[ind]-'a']) {
        cur = cur->children[s[ind]-'a'];
        ind++;
    }
    while (ind < (int)s.size()) {
        cur->children[s[ind] - 'a'] = new node(s[ind]);
        cur = cur->children[s[ind]-'a'];
        ind++;
    }
    cur->mark++;
}

bool Trie::find_string(std::string s) {
    for (char c : s) {
        if (c - 'a' < 0 || 'z' - c < 0) {
            return false;
        }
    }
    node *cur = root;
    int ind = 0;
    while (ind < (int)s.size() && cur->children[s[ind]-'a']) {
        cur = cur->children[s[ind]-'a'];
        ind++;
    }
    if (ind == (int)s.size() && cur->mark) {
        return true;
    }
    return false;   
}