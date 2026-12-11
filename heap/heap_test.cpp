#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "heap.h"
#include "doctest.h"

TEST_CASE("Heap: empty heap") {
    Heap<int> heap;

    
    CHECK(heap.is_empty());
    CHECK(!heap.size());
} 

TEST_CASE("Heap: one element heap") {
    Heap<int> heap;

    heap.Push(1000);

    CHECK(!heap.is_empty());
    CHECK(heap.size() == 1);
    CHECK(heap.top() == 1000);
}

TEST_CASE("Heap: push") {
    Heap<int> heap;


    heap.Push(4); 
    heap.Push(10); 
    heap.Push(3);
    heap.Push(8); 
    heap.Push(15); 
    heap.Push(1);


    CHECK(heap.size() == 6);
    CHECK(heap.top() == 15);
    CHECK(heap.Pop() == 15);
    CHECK(heap.Pop() == 10);
    CHECK(heap.Pop() == 8);
    CHECK(heap.Pop() == 4);
    CHECK(heap.Pop() == 3);
    CHECK(heap.Pop() == 1);
    CHECK(heap.is_empty());
}

TEST_CASE("Heap: pop 1") {
    Heap<int> heap;

    heap.Push(42);
    
    CHECK(heap.Pop() == 42);
    CHECK(heap.is_empty());
    CHECK(!heap.size());
}

TEST_CASE("Heap: pop 2") {
    Heap<int> heap;


    heap.Push(1); 
    heap.Push(4); 
    heap.Push(2); 
    heap.Push(3);


    CHECK(heap.Pop() == 4);
    CHECK(heap.top() == 3);
    CHECK(heap.Pop() == 3);
    CHECK(heap.Pop() == 2);
    CHECK(heap.Pop() == 1);
    CHECK(heap.is_empty());
}

TEST_CASE("Heap: push 2") {
    Heap<int> heap;


    heap.Push(1); 
    heap.Push(-1); 
    heap.Push(1); 
    heap.Push(0); 
    heap.Push(0);


    CHECK(heap.size() == 5);
    CHECK(heap.top() == 1);
    CHECK(heap.Pop() == 1);
    CHECK(heap.Pop() == 1);
    CHECK(heap.Pop() == 0);
    CHECK(heap.Pop() == 0);
    CHECK(heap.Pop() == -1);
    CHECK(heap.is_empty());
}

TEST_CASE("Heap: constructor with vector") {
    std::vector<int> values = {8, 1, 2, 10, 5, -1};
    Heap<int> heap(values);


    CHECK(heap.size() == 6);
    CHECK(heap.top() == 10);
    CHECK(heap.Pop() == 10);
    CHECK(heap.Pop() == 8);
    CHECK(heap.Pop() == 5);
    CHECK(heap.Pop() == 2);
    CHECK(heap.Pop() == 1);
    CHECK(heap.Pop() == -1);
    CHECK(heap.is_empty());
}

TEST_CASE("Heap: constructor with empty vector") {
    std::vector<int> values;

    Heap<int> heap(values);
    

    CHECK(heap.is_empty());
    CHECK(heap.size() == 0);
}

