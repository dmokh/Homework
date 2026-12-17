#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "list.h"

TEST_CASE("List: Empty List") {
    DoublyLinkedList l;
    CHECK(l.empty());
    CHECK(!l.size());
}

TEST_CASE("List: One element") {
    DoublyLinkedList l;
    
    
    
    l.push_back(100);


    CHECK(!l.empty());
    CHECK(l.size() == 1);
    CHECK(l.get(0)->data == 100);
}

TEST_CASE("List: more elements") {
    DoublyLinkedList l;
    

    l.push_back(100);
    l.push_back(200);
    l.push_back(300);
    l.push_back(400);
    l.push_back(500);
    
    
    CHECK(l.size() == 5);
    CHECK(l.get(4)->data == 500);
    CHECK(l.get(2)->data == 300);
    CHECK(l.get(1)->data == 200);
    CHECK((l.find(300, true)->data == 300));
    CHECK((l.find(500, true)->data == 500));
    CHECK(l.find_max()->data == 500);
}

TEST_CASE("List: insertion after") {
    DoublyLinkedList l;
    
    
    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);

    
    l.insert_after(10000, 5);
    CHECK(l.get(6)->data == 10000);
    CHECK(l.get(0)->data == 1000);
    CHECK(l.get(1)->data == 1);
    CHECK(l.get(4)->data == 5);
    CHECK(l.get(5)->data == 23);
}

TEST_CASE("List: insertion before") {
    DoublyLinkedList l;

    
    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);


    l.insert_before(200, 0);
    CHECK(l.get(0)->data == 200);
    CHECK(l.get(1)->data == 1000);
    CHECK(l.get(4)->data == 10);
    CHECK(l.get(5)->data == 5);
}

TEST_CASE("List: changing") {
    DoublyLinkedList l;


    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);
    l.change(100, 0);
    
    
    CHECK(l.size() == 6);
    CHECK(l.get(0)->data == 100);
    CHECK(l.get(1)->data == 1);
}

TEST_CASE("List: pop 1") {
    DoublyLinkedList l;
    
    
    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);
    l.pop_back();
    l.pop_front();
    
    
    CHECK(l.size() == 4);
    CHECK(l.get(0)->data == 1);
    CHECK(l.get(3)->data == 5);
}

TEST_CASE("List: pop 2") {
    DoublyLinkedList l;
    
    
    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);
    l.pop_back();
    l.pop_front();
    l.pop(1);
    l.pop(2);

    CHECK(l.size() == 2);
    CHECK(l.get(0)->data == 1);
    CHECK(l.get(1)->data == 10);
}

TEST_CASE("List: pop 3") {
    DoublyLinkedList l;
    
    
    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);
    l.pop_back();
    l.pop_front();
    l.pop(1);
    l.pop(2);
    l.pop(1);
    l.pop(0);


    CHECK(l.empty());
}

TEST_CASE("List: pop 4") {
    DoublyLinkedList l;
    
    
    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);
    l.pop_back();
    l.pop_front();
    l.pop(1);
    l.pop(2);
    l.pop(1);
    l.pop(0);
    l.push_back(2);
    l.push_back(1);
    l.push_back(100);
    l.push_back(1);
    l.push_back(2);
    l.push_back(100);
    l.pop_by_value(1);


    CHECK(l.get(0)->data == 2);
    CHECK(l.get(1)->data == 100);
    CHECK(l.get(2)->data == 1);
}

TEST_CASE("List: pop 5") {
    DoublyLinkedList l;
    
    
    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);
    l.pop_back();
    l.pop_front();
    l.pop(1);
    l.pop(2);
    l.pop(1);
    l.pop(0);
    l.push_back(2);
    l.push_back(1);
    l.push_back(100);
    l.push_back(1);
    l.push_back(2);
    l.push_back(100);
    l.pop_by_value(1);
    l.pop_all_by_value(100);


    CHECK(l.size() == 3);
    CHECK(l.get(1)->data == 1);
}

TEST_CASE("List: additional pop tests") {
    DoublyLinkedList l;


    l.push_back(7);
    l.push_back(2);
    l.push_back(7);
    l.push_back(3);
    l.push_back(7);
    l.pop_all_by_value(7);


    CHECK(l.size() == 2);
    CHECK(l.get(0)->data == 2);
    CHECK(l.get(1)->data == 3);
    CHECK(l.get(0)->prev == nullptr);
    CHECK(l.get(0)->next == l.get(1));
    CHECK(l.get(1)->prev == l.get(0));
    CHECK(l.get(1)->next == nullptr);
}


TEST_CASE("List: find values") {
    DoublyLinkedList l;


    l.push_back(1);
    l.push_back(2);
    l.push_back(10);
    l.push_back(5);
    l.push_back(23);
    l.push_front(1000);
    l.pop_by_value(1000);
    

    CHECK(l.find(10, true) == l.get(2));
    CHECK(l.find(1000, false) == nullptr);
    CHECK(l.find(1000, true) == nullptr);
    CHECK(l.find_max()->data == 23);
}

TEST_CASE("List: adding") {
    DoublyLinkedList a, b;
    
    
    a.push_back(1);
    a.push_back(2);
    a.push_back(1000);
    b.push_back(2000);
    b.push_back(3);
    b.push_back(-1);
    a.add(&b);


    CHECK(a.size() == 6);
    CHECK(a.get(3)->data == 2000);
    CHECK(a.get(4)->data == 3);
    CHECK(a.get(5)->data == -1);
    CHECK(a.get(0)->data == 1);
}

TEST_CASE("List: correct other function's work") {
    DoublyLinkedList a, b;


    a.push_back(1);
    a.push_back(2);
    a.push_back(1000);
    b.push_back(2000);
    b.push_back(3);
    b.push_back(-1);
    a.print();
    b.print();
    
    
    CHECK(a.is_ordered());
    CHECK(!b.is_ordered());
}

TEST_CASE("List: coorect other function's work 2") {
    DoublyLinkedList a, b;


    a.push_back(1);
    a.push_back(2);
    a.push_back(1000);
    b.push_back(2000);
    b.push_back(3);
    b.push_back(-1);
    a.clear();
    b.clear();
    b.push_back(10);
    b.push_back(-10);
    
    
    CHECK(a.is_ordered());
    CHECK(!b.is_ordered());
}

TEST_CASE("List: find from both ends and missing value") {
    DoublyLinkedList l;
    l.push_back(5);
    l.push_back(8);
    l.push_back(5);

    CHECK(l.find(5, true) == l.get(0));
    CHECK(l.find(5, false) == l.get(2));
    CHECK(l.find(8, false) == l.get(1));
    CHECK(l.find(99, true) == nullptr);
    CHECK(l.find(99, false) == nullptr);
}



