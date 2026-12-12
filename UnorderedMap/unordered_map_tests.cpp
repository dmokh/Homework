#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "unordered_map.h"
#include "doctest.h"
#include <random>

TEST_CASE("Unordered map: one element in map") {
    unordered_map<int, int> umap;
    umap.push(10, 1);

    
    CHECK(umap.get(10) == 1);
    CHECK(umap.contains(10));
    CHECK(!umap.contains(11));
}

TEST_CASE("Unordered map: pop") {
    unordered_map<int, int> umap;

    umap.push(2, 3);
    umap.push(1, 4);
    umap.push(3, 100);
    umap.pop(2);
    umap.pop(1);

    CHECK(!umap.contains(1));
    CHECK(!umap.contains(2));
    CHECK(umap.contains(3));
    CHECK(umap.get(3));
}

TEST_CASE("Unordered map: clear") {
    unordered_map<int, int> umap;

    umap.push(10, 1000);
    umap.change(10, 1001);
    umap.push(5, 1);
    umap.push(1, 5);
    umap.change(1, 2);

    umap.clear();

    CHECK(!umap.contains(10));
    CHECK(!umap.contains(1));
    CHECK(!umap.contains(5));
}

TEST_CASE("Unordered map: big test") {
    std::mt19937 gen(533533);
    unordered_map<int, int> umap;
    std::vector<int> a(1000);
    for (int i = 0; i < 1000; i++) {
        a[i] = gen();
        umap.push(i, a[i]);
        // umap.change(i, a[i]-1);
        // umap.change(i, a[i]);
    }

    
    for (int i = 0; i < 1000; i++) {
        CHECK(umap.get(i) == a[i]);
        CHECK(umap.contains(i));
    }
}

