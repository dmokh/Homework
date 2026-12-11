#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "bst.h"
#include "doctest.h"

TEST_CASE("BST: empty bst") {
    BinarySearchTree bst;
    

    CHECK(bst.empty());
    CHECK(!bst.size());
    CHECK(!bst.root);
}

TEST_CASE("BST: one element") {
    BinarySearchTree bst;

    bst.insert(100);

    CHECK(!bst.empty());
    CHECK(bst.size() == 1);
    CHECK(bst.root->value == 100);
    CHECK(bst.contains(100));
}

TEST_CASE("BST: erase 1") {
    BinarySearchTree bst;

    bst.insert(10);
    bst.insert(5);
    bst.insert(10000);
    bst.erase(10);
    bst.erase(5);

    CHECK(bst.size() == 1);
    CHECK(bst.contains(10000));
    CHECK(!bst.contains(10));
    CHECK(!bst.contains(5));
    CHECK(bst.root->value == 10000);
}

TEST_CASE("BST: erase 2") {
    BinarySearchTree bst;

    bst.insert(10);
    bst.insert(5);
    bst.insert(10);
    bst.erase(5);
    bst.erase(10);

    CHECK(bst.empty());
    CHECK(!bst.contains(10));
    CHECK(bst.size() == 0);
    CHECK(!bst.root);
}

TEST_CASE("BST: print and contains") {
    BinarySearchTree bst;
    
    bst.insert(100);
    bst.insert(100);
    bst.insert(5);
    bst.insert(11);
    bst.erase(100);
    bst.insert(10);
    bst.erase(11);
    bst.print();


    CHECK(bst.size() == 2);
    CHECK(!bst.contains(100));
    CHECK(bst.contains(5));
    CHECK(bst.contains(10));
    CHECK(!bst.contains(11));
}
