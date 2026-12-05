#include "unordered_map.h"
#include <iostream>
int main() {
    unordered_map<int, int> umap;
    umap.push(10, 200);
    umap.push(200, 10);
    umap.push(1, -2);
    umap.push(2, 2);
    umap.push(3, 3);
    umap.push(4, 4);
    umap.push(5, 5);
    umap.push(6, 6);
    umap.push(100, 100);
    for (int i = 14; i < 40; i++) {
        umap.push(i, i);
    }
    umap.change(10, 20);
    std::cout << umap.get(200) << ' ' << umap.get(10) << ' ' << umap.size() << '\n';
    umap.pop(200);
    std::cout << umap.size() << ' ' << umap.get(10) << '\n';
    for (int i = 39; i >= 14; i--) {
        std::cout << umap.pop(i) << '\n';
    }
    umap.pop(10);
    umap.pop(1);
    umap.pop(2);
    umap.pop(3);
    umap.clear();
    std::cout << umap.size() << '\n';
}

