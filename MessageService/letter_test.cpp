#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#endif

#include "doctest.h"
#include "letter.h"

TEST_CASE("Sending letters") {
    User a("a");
    User b("b");
    Letter x(a, b, "-_-", "yandex", 1);
    Letter y(b, a, "^-^", "gmail", 2);
    Letter z(a, b, "o-o", "yandex", 3);


    CHECK_NOTHROW(b.recieve(x));
    CHECK_NOTHROW(a.recieve(y));
    CHECK_NOTHROW(b.recieve(z));
    CHECK(x.getAddress() == "yandex");
    CHECK(y.getAddress() == "gmail");
    CHECK(z.getAddress() == "yandex");
    CHECK(x.type() == messageType::letter);
    CHECK(y.type() == messageType::letter);
    CHECK(z.type() == messageType::letter);
    CHECK(x.cost() == 1);
    CHECK(y.cost() == 2);
    CHECK(z.cost() == 3);
    CHECK(x.getText() == "-_-");
    CHECK(y.getText() == "^-^");
    CHECK(z.getText() == "o-o");
    CHECK(x.getSender() == &a);
    CHECK(y.getSender() == &b);
    CHECK(z.getSender() == &a);
    CHECK(x.getRecipient() == &b);
    CHECK(y.getRecipient() == &a);
    CHECK(z.getRecipient() == &b);
}

TEST_CASE("Check setters") {
    User a("a");
    User b("b");
    Letter x(a, b, "-_-", "yandex", 1);

    x.setAddress("gmail");
    x.setRecipient(a);
    x.setSender(b);
    x.setText("^-^");
    
    CHECK(x.getAddress() == "gmail");
    CHECK(x.getRecipient() == &a);
    CHECK(x.getSender() == &b);
    CHECK(x.getText() == "^-^");
    CHECK(x.cost() == 1);
}
