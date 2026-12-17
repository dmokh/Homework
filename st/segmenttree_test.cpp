#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "segmenttree.h"
#include <random>

TEST_CASE("Segment Tree: test without changes") {
    std::vector<int> a = {1, 2, 3, 4, 5};
    SegmentTree st(a);

    for (int i = 0; i < 5; i++) {
        CHECK(st.get(i) == a[i]);
    }
}

TEST_CASE("Segment Tree: test with changes") {
    std::vector<int> a = {1, 2, 3, 4, 5};
    SegmentTree st(a);

    int add = 0;
    for (int i = 0; i < 100; i++) {
        st.change(0, 5, i);
        add += i;
        for (int j = 0; j < 5; j++) {
            CHECK(st.get(j) == a[j] + add);
        }
    }
}

TEST_CASE("Segment Tree: big test") {
    std::vector<int> a(1000);
    for (int i = 0; i < 1000; i++) a[i] = (5 * i + 6 * i * i) % 10000;
    SegmentTree st(a);

    int add = 0;
    for (int i = 0; i < 10000; i++) {
        st.change(0, 1000, i);
        add += i;
        for (int j = 0; j < 1000; j++) {
            CHECK(st.get(j) == a[j] + add);
        }
    }
}

TEST_CASE("Segment tree: test with a checker") {
    std::mt19937 gen(533533);
    std::vector<int> a(1000);
    for (int i = 0; i < 1000; i++) a[i] = gen() % 2000000 - 1000000;
    SegmentTree st(a);

    
    for (int i = 0; i < 100; i++) {
        int l = gen() % 1000;
        int r = gen() % (1000 - l - 1) + l + 1;
        int x = gen() % 20000 - 10000;
        for (int j = l; j < r; j++) {
            a[j] += x;
        }
        st.change(l, r, x);
        for (int j = 0; j < 1000; j++) {
            CHECK(st.get(j) == a[j]);
        }
    }
}
