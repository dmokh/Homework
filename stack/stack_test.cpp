#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "stack.h"

TEST_CASE("Stack: empty stack") {
    Stack st;


    CHECK(st.isEmpty());
    CHECK(st.size() == 0);
    CHECK(!st.front());
}

TEST_CASE("Stack: one element") {
    Stack st;

    st.add(100);

    CHECK(!st.isEmpty());
    CHECK(st.front()->data == 100);
    CHECK(st.size() == 1);
}

TEST_CASE("Stack: front") {
    Stack st;

    st.add(100);
    st.add(-100);

    CHECK(st.front()->data == -100);
    CHECK(st.front()->next->data == 100);
    CHECK(!st.front()->next->next);
}

TEST_CASE("Stack: pop 1") {
    Stack st;

    st.add(100);
    st.add(1000);
    st.pop();
    st.pop();

    CHECK(st.isEmpty());
    CHECK(!st.size());
    CHECK(!st.front());
}

TEST_CASE("Stack: pop 2") {
    Stack st;

    st.add(100);
    st.add(10000);
    st.add(220);
    st.add(1e9);
    st.pop();
    st.pop();
    st.add(0.5);

    CHECK(st.front()->data == 0.5);
    CHECK(st.front()->next->data == 10000);
}

TEST_CASE("Stack: clear") {
    Stack st;

    st.add(100);
    st.add(1000000);
    st.add(2);
    st.add(356);
    st.pop();
    st.clear();

    CHECK(st.isEmpty());
    CHECK(!st.front());
    CHECK(!st.size());
}