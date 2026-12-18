#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#endif

#include "doctest.h"
#include "message_service.h"
#include "email.h"

TEST_CASE("Unregistered sender") {
    User a("a");
    User b("b");
    
    Email to(a, b, std::string(30, 'a'), "AAA", 30);
    Email from(b, a, std::string(10, 'b'), "BBB", 10);

    MessageService yandex;

    b.register_in(yandex);

    CHECK_THROWS(a.send_message(to));
    CHECK_NOTHROW(b.send_message(from));
    CHECK(a.getService() == nullptr);
    CHECK(b.getService() == &yandex);
}

TEST_CASE("Unregistered recipient") {
    User a("a");
    User b("b");
    
    Email to(a, b, std::string(30, 'a'), "AAA", 30);
    Email from(b, a, std::string(10, 'b'), "BBB", 10);

    MessageService yandex;

    a.register_in(yandex);

    CHECK_NOTHROW(a.send_message(to));
    CHECK_THROWS(b.send_message(from));
    CHECK(a.getService() == &yandex);
    CHECK(b.getService() == nullptr);
}

TEST_CASE("Registered emails") {
    User a("a");
    User b("b");
    
    Email to(a, b, std::string(30, 'a'), "AAA", 30);
    Email from(b, a, std::string(10, 'b'), "BBB", 10);

    MessageService yandex;

    a.register_in(yandex);
    b.register_in(yandex);

    CHECK_NOTHROW(a.send_message(to));
    CHECK_NOTHROW(b.send_message(from));
    CHECK(yandex.pending_count() == 2);
    CHECK(yandex.total_cost() == 40);
    CHECK_NOTHROW(yandex.deliver_next());
    CHECK(a.inbox_size() == 0);
    CHECK(b.inbox_size() == 1);
    CHECK(b.get_last_message() == &to);
    CHECK(yandex.pending_count() == 1);
    CHECK(yandex.total_cost() == 10);
    CHECK_NOTHROW(yandex.deliver_next());
    CHECK(yandex.pending_count() == 0);
    CHECK(yandex.total_cost() == 0);
    CHECK_NOTHROW(yandex.deliver_next());
    CHECK(yandex.pending_count() == 0);
    CHECK(yandex.total_cost() == 0);
    CHECK(a.getService() == &yandex);
    CHECK(b.getService() == &yandex);
    CHECK(a.inbox_size() == 1);
    CHECK(b.inbox_size() == 1);
    CHECK(a.get_last_message() == &from);
    CHECK(b.get_last_message() == &to);
}

TEST_CASE("Unregistering") {
    User a("a");
    User b("b");
    
    Email to(a, b, std::string(30, 'a'), "AAA", 30);
    Email from(b, a, std::string(10, 'b'), "BBB", 10);

    MessageService yandex;
    MessageService gmail;

    b.register_in(yandex);
    a.register_in(yandex);
    b.register_in(gmail);

    CHECK_NOTHROW(a.send_message(to));
    CHECK_NOTHROW(b.send_message(from));
    CHECK_THROWS(gmail.deliver_next());
    CHECK(a.getService() == &yandex);
    CHECK(b.getService() == &gmail);
}

