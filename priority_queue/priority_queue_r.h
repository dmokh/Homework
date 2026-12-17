#ifndef PRIORITY_QUEUE_R_H
#define PRIORITY_QUEUE_R_H

/*
Файл реализации как и в heap является не .cpp, а .h файлов, поскольку 
класс PriorityQueue является шаблонным, и написать его реализацию необходимо
в .h файле, который позже нужно инклюдировать в priority_queue.h
*/

template <typename T>
std::ostream& operator<<(std::ostream& out, Item<T> & item) {
    out << item.value;
    return out;
}

template <typename T>
Item<T>::Item() : value(T()), prior(0) {
}

template <typename T>
Item<T>::Item(T _value, int _prior) : value(_value), prior(_prior) {
    
}

template <typename T>
bool Item<T>::operator<(Item & other) {
    return this->prior < other.prior;
}

template <typename T>
bool Item<T>::operator>(Item & other) {
    return this->prior > other.prior;
}

template <typename T>
bool Item<T>::operator==(Item & other) {
    return this->prior == other.prior;
}

template <typename T>
Item<T>::~Item() {
}

template <typename T>
PriorityQueue<T>::PriorityQueue() : heap() {

}

template <typename T>
PriorityQueue<T>::~PriorityQueue() {
}

template <typename T>
T PriorityQueue<T>::find_max() {
    if (heap.is_empty()) {
        throw std::out_of_range("Try to find element in empty queue");
    }
    return this->heap.top().value;
}

template <typename T>
void PriorityQueue<T>::push(T value, int prior) {
    Item<T> item(value, prior);
    heap.Push(item);
}

template <typename T>
T PriorityQueue<T>::pop() {
    if (heap.is_empty()) {
        throw std::invalid_argument("Try to pop from empty queue");
    }
    return heap.Pop().value;
}

template <typename T>
int PriorityQueue<T>::size() {
    return heap.size();
} 

template <typename T>
bool PriorityQueue<T>::empty() {
    return heap.is_empty();
}

template <typename T>
void PriorityQueue<T>::merge(PriorityQueue<T> b) {
    while (!b.empty()) {
        push(b.heap.top().value, b.heap.top().prior);
        b.pop();
    }
}

#endif
