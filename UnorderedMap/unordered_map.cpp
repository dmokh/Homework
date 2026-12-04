#include "unordered_map.h"
#include <iostream>
int main() {
    unordered_map<int, int> umap;
    umap.push(10, 200);
    umap.push(200, 10);
    umap.push(1, -2);
    umap.change(10, 20);
    std::cout << umap.get(200) << ' ' << umap.get(10) << ' ' << umap.size() << '\n';
    umap.pop(200);
    std::cout << umap.size() << ' ' << umap.get(10) << '\n';
    umap.pop(10);
    umap.pop(1);
    std::cout << umap.size() << '\n';
}

