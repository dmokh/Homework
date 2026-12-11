#include "list.h"

DoublyLinkedList::DoublyLinkedList() : header(nullptr), last(nullptr) {};

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

bool DoublyLinkedList::empty() {
    return header == nullptr;
}

void DoublyLinkedList::push_back(double x) {
    value* it = header;
    while (it != nullptr && it->next != nullptr) {
        it = it->next;
    }
    value *new_el = new value{0, nullptr, nullptr};
    new_el->data = x;
    new_el->prev = it;
    if (it != nullptr) {
        it->next = new_el;
        last = new_el;
    } else {
        header = new_el;
        last = new_el;
    }
}

void DoublyLinkedList::push_front(double x) {
    value *new_el = new value{0, nullptr, nullptr};
    new_el->data = x;
    new_el->next = header;
    header->prev = new_el;
    header = new_el;
}

void DoublyLinkedList::insert_before(double x, int i) {
    int j = 0;
    value* it = header;
    while (j != i && it != nullptr && it->next != nullptr) {
        it = it->next;
        j++;
    }
    if (j == i) {
        value* new_el = new value{0, nullptr, nullptr};
        new_el->data = x;
        new_el->prev = it->prev;
        new_el->next = it;
        if (it->prev) {
            it->prev->next = new_el;
        } else {
            header = new_el;
        }
        it->prev = new_el;
    } else {
        throw std::range_error("Index is too large");
    }
}

int DoublyLinkedList::size() {
    int i = 0;
    value* it = header;
    while (it != nullptr) {
        it = it->next;
        i++;
    }
    return i;
}

void DoublyLinkedList::insert_after(double x, int i) {
    int j = 0;
    value* it = header;
    while (j != i && it != nullptr && it->next != nullptr) {
        it = it->next;
        j++;
    }
    if (j == i) {
        value *new_el = new value{0, nullptr, nullptr};
        new_el->data = x;
        new_el->next = it->next;
        new_el->prev = it;
        if (it->next) {
            it->next->prev = new_el;
        } else {
            last = new_el;
        }
        it->next = new_el;
        if (i == size() - 1) {
            last = new_el;
        }
    } else {
        throw std::out_of_range("Index is too large");
    }
}

void DoublyLinkedList::change(double x, int i) {
    int j = 0;
    value* it = header;
    while (j != i && it->next != nullptr) {
        it = it->next;
        j++;
    }
    if (i == j) {
        it->data = x;
        if (i == size() - 1) {
            last = it;
        }
    } else {
        throw std::out_of_range("Index is too large");
    }
}

void DoublyLinkedList::pop_back() {
    value* it = header;
    while (it && it->next) {
        it = it->next;
    }
    if (it != nullptr) {
        if (it->prev != nullptr) {
            it->prev->next = nullptr;
        } else {
            header = nullptr;
        }
        last = it->prev;
        delete it;
    } else {
        throw std::out_of_range("List is empty");
    }
}

void DoublyLinkedList::pop_front() {
    value *it = header;
    if (it != nullptr) {
        header = header->next;
    }
    if (header != nullptr) {
        header->prev = nullptr;
    } else {
        last = header;
    }
    if (it) {
        delete it;
    } else {
        throw std::out_of_range("List is empty");
    }
    
}


void DoublyLinkedList::pop(int i) {
    int j = 0;
    value* it = header;
    while (j != i && it->next != nullptr) {
        it = it->next;
        j++;
    }
    if (i == j) {
        if (it != nullptr) {
            if (i == size() - 1) {
                last = it->prev;
                if (!last) {
                    header = last;
                }
            }
            if (it->prev != nullptr) {
                it->prev->next = it->next;
            }
            if (it->next != nullptr) {
                it->next->prev = it->prev;
            }
            if (i == 0) {
                header = it->next;
            }
            delete it;
        }
    } else {
        throw std::out_of_range("Index is too large");
    }
}

void DoublyLinkedList::pop_by_value(double x) {
    value* it = header;
    while (it != nullptr && it->data != x) {
        it = it->next;
    }
    if (it != nullptr && it->data == x) {
        if (it->prev != nullptr) {
            it->prev->next = it->next;
        } else {
            header = header->next;
        }
        if (it->next != nullptr) {
            it->next->prev = it->prev;
        } else {
            last = it->prev;
        }
        delete it;
    } else {
        throw std::invalid_argument("Value is not in list");
    }
}

void DoublyLinkedList::pop_all_by_value(double x) {
    value* it = header;
    while (it != nullptr) {
        if (it->data == x) {
            value* it2 = it;
            if (it->prev != nullptr) {
                it->prev->next = it->next;
            } else {
                header = header->next;
            }
            if (it->next != nullptr) {
                it->next->prev = it->prev;
            }
            if (it == last) {
                last = it->prev;
            }
            it = it->next;
            delete it2;
        } else {
            it = it->next;
        }
    }
}

value* DoublyLinkedList::find(double x, bool from_begin = true) {
    value* it = nullptr;
    if (from_begin) {
        it = header;
        while (it != nullptr && x != it->data) {
            it = it->next;
        }
    } else {
        it = last;
        while (it != nullptr && x != it->data) {
            it = it->prev;
        }
    }
    return it;
}

value* DoublyLinkedList::find_max() {
    value* mx = nullptr;
    value* it = header;
    while (it != nullptr) {
        if (mx == nullptr || it->data > mx->data) {
            mx = it;
        }
        it = it->next;
    }
    return mx;
}

bool DoublyLinkedList::is_ordered() {
    value* it = header;
    while (it != nullptr) {
        if (it->prev != nullptr) {
            if (it->prev->data > it->data) {
                return false;
            }
        }
        it = it->next;
    }
    return true;
}


void DoublyLinkedList::clear() {
    value* it = header;
    while (it != nullptr) {
        value* it2 = it->next;
        delete it;
        it = it2;
    }
    header = nullptr;
    last = nullptr;
}

void DoublyLinkedList::print() {
    value* it = header;
    while (it != nullptr) {
        std::cout << it->data << ' ';
        it = it->next;
    }
}

value* DoublyLinkedList::get(int i) {
    value* it = header;
    int j = 0;
    while (it != nullptr && j != i) {
        it = it->next;
        j++;
    }
    if (it) {
        return it;
    } else {
        throw std::out_of_range("Index is too large");
    }
}

void DoublyLinkedList::add(DoublyLinkedList* list2) {
    value* it = last;
    value* it2 = list2->header;
    while (it2 != nullptr) {
        value *new_el = new value{0, nullptr, nullptr};
        new_el->data = it2->data;
        new_el->prev = it;
        if (it) {
            it->next = new_el;
            it = it->next;
        } else {
            header = new_el;
            it = header;
        }
        it2 = it2->next;
    }
}


