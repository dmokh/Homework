#ifndef LIST_H
#define LIST_H
#include <iostream>

struct value {
    double data;
    value* next;
    value* prev;
};
class DoublyLinkedList {
private:
    value* header;
    value* last;

public:

    DoublyLinkedList();

    ~DoublyLinkedList() ;

    bool empty();

    void push_back(double x);

    void push_front(double x);

    void insert_before(double x, int i);

    int size();

    void insert_after(double x, int i);

    void change(double x, int i);
    
    void pop_back();

    void pop_front();

    void pop(int i);

    void pop_by_value(double x);

    void pop_all_by_value(double x);
    
    value* find(double x, bool from_begin);
    
    value* find_max();

    bool is_ordered();

    void clear();

    void print();
    
    value* get(int i);

    void add(DoublyLinkedList* list2);

};


#endif