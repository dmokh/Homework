#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#endif

#include "doctest.h"
#include "user.h"
#include "email.h"
#include <stdexcept>

TEST_CASE("Creating users") {
    User a("a");
    User b("b");
    User c("c");

    a.setName("b");
    b.setName("c");
    c.setName("a");

    CHECK(a.getName() == "b");
    CHECK(b.getName() == "c");
    CHECK(c.getName() == "a");
}

TEST_CASE("Changing name") {
    User a("a");
    
    a.setName("b");

    CHECK(a.getName() == "b");
}

TEST_CASE("Recieving") {
    User a = User("a");
    
    Email b(a, a, "ЮМШ", "533", 0);

    a.recieve(b);
    
    CHECK(b.getRecipient() == &a);
}

TEST_CASE("Wrong Recieving") {
    User a("a");
    User b("b");
    Email e(a, b, "ЮМШ", "533", 0);

    CHECK_THROWS(a.recieve(e));
}

TEST_CASE("Sending a message") {
    User a("a");
    User b("b");
    Email e(a, b, "ЮМШ", "533", 0);
    MessageService yandex;
    a.register_in(yandex);
    

    a.send_message(e);
}

TEST_CASE("Registering and checking methods") {
    User a("a");

    MessageService yandex;
    MessageService gmail;
    Email email(a, a, "text", "subject", 4);

    a.register_in(yandex);
    a.register_in(gmail);

    CHECK_NOTHROW(a.send_message(email));
    CHECK(a.getService() == &gmail);
    CHECK(a.inbox_size() == 0);
    CHECK(gmail.pending_count() == 1);
    CHECK(gmail.total_cost() == 4);
    CHECK_NOTHROW(gmail.deliver_next());
    CHECK(a.inbox_size() == 1);
    CHECK(a.get_last_message() == &email);
}