#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#endif

#include "doctest.h"
#include "email.h"

TEST_CASE("Sending emails") {
    User a("a");
    User b("b");
    Email x(a, b, std::string(21, '1'), "math", 1);
    Email y(b, a, std::string(21, '2'), "phys", 2);
    Email z(a, b, std::string(21, '3'), "prog", 3);


    CHECK_NOTHROW(b.recieve(x));
    CHECK_NOTHROW(a.recieve(y));
    CHECK_NOTHROW(b.recieve(z));
    CHECK(x.preview() == "math"+std::string(20, '1')+"...");
    CHECK(y.preview() == "phys"+std::string(20, '2')+"...");
    CHECK(z.preview() == "prog"+std::string(20, '3')+"...");
    CHECK(x.type() == messageType::email);
    CHECK(y.type() == messageType::email);
    CHECK(z.type() == messageType::email);
    CHECK(x.cost() == 1);
    CHECK(y.cost() == 2);
    CHECK(z.cost() == 3);
    CHECK(x.getText() == std::string(21, '1'));
    CHECK(y.getText() == std::string(21, '2'));
    CHECK(z.getText() == std::string(21, '3'));
    CHECK(x.getSender() == &a);
    CHECK(y.getSender() == &b);
    CHECK(z.getSender() == &a);
    CHECK(x.getRecipient() == &b);
    CHECK(y.getRecipient() == &a);
    CHECK(z.getRecipient() == &b);
    CHECK(x.getSubject() == "math");
    CHECK(y.getSubject() == "phys");
    CHECK(z.getSubject() == "prog");
}

TEST_CASE("Check setters") {
    User a("a");
    User b("b");
    Email x(a, b, std::string(21, '1'), "math", 1);

    x.setRecipient(a);
    x.setSender(b);
    x.setText("text");
    x.setSubject("phys");
    
    CHECK(x.preview() == "phystext");
    CHECK(x.getRecipient() == &a);
    CHECK(x.getSender() == &b);
    CHECK(x.getText() == "text");
    CHECK(x.cost() == 1);
    CHECK(x.getSubject() == "phys");
}
