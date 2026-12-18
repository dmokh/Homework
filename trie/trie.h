#ifndef TRIE_H
#define TRIE_H
#include <iostream>
#include <vector>
#include <string>

struct node {
    char c;

    int mark;

    std::vector<node*> children;

    node* par;

    node(char _c);

    node(char _c, bool _mark);

    ~node();
};


class Trie {
private:
    node *root;
    
public:

    Trie();

    ~Trie();

    void add_string(std::string s);

    bool find_string(std::string s);
};

#endif