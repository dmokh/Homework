#include "priority_queue.h"

int main() {
    PriorityQueue<int> pq;
    pq.push(2, 10);
    pq.push(100, 1);
    pq.push(-10, 1);
    std::cout << pq.find_max() << '\n';
    pq.pop();
    std::cout << pq.find_max() << '\n';
    PriorityQueue<int> pq2;
    pq2.push(10000, 1);
    pq2.push(-100, 15);
    pq.merge(pq2);
    std::cout << pq.size() << ' ' << pq.find_max() << '\n';
}