#include "stack.h"

value::value(double _data, value* _next, value* _prev) : data(_data), next(_next), prev(_prev) {

}

Stack::Stack() : header(nullptr) {

};

Stack::~Stack() {
    clear();
}

bool Stack::isEmpty() {
    return header == nullptr;
}

void Stack::add(double x) {
    value* new_el = new value(x, header, nullptr);
    if (header != nullptr) {
        header->prev = new_el;
    }
    header = new_el;
}

void Stack::pop() {
    value* it = header;
    if (header != nullptr) {
        header = header->next;
        header->prev = nullptr;
    }
    if (it) {
        delete it;
    } else {
        throw std::out_of_range("List is empty");
    }
}

int Stack::size() {
    int x = 0;
    value* it = header;
    while (it != nullptr) {
        x++;
        it = it->next;
    }
    return x;
}

value* Stack::front() {
    return header;
}

void Stack::clear() {
    value* it = header;
    while (it != nullptr) {
        value *it2 = it;
        it = it->next;
        delete it2;
    }
    header = nullptr;
}
