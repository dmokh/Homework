#ifndef STACK_H
#define STACK_H

#include <iostream>

struct value {
    double data;
    value* next;
    value* prev;
    value(double _data, value* _next, value* _prev);
};

class Stack {
private:
    value* header;

public:

    Stack();

    ~Stack();

    bool isEmpty();

    void add(double x);

    void pop();

    int size();

    value* front();

    void clear();

};

#endif