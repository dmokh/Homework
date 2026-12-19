#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "card_payment.h"
#include "cash_payment.h"
#include "crypto_payment.h"
#include "order.h"

TEST_CASE("Card Payment") {
    CardPayment card("Dymok", "533533533");

    card.setCardNumber("533533");
    card.setOwner("dmokh");

    CHECK(card.getCardNumber() == "533533");
    CHECK(card.commision(100) == 2.0);
    CHECK(card.getName() == "card");
    CHECK(card.getOwner() == "dmokh");
}

TEST_CASE("Cash Payment") {
    CashPayment cash("Dymok");

    cash.setOwner("dmokh");

    CHECK(cash.commision(100) == 0.0);
    CHECK(cash.getName() == "cash");
    CHECK(cash.getOwner() == "dmokh");
} 

TEST_CASE("Crypto Payment") {
    CryptoPayment crypto("Dymok", "cool crypto wallet");

    crypto.setOwner("dmokh");
    crypto.setWallet("bad crypto wallet");
    
    CHECK(crypto.getOwner() == "dmokh");
    CHECK(crypto.getName() == "crypto");
    CHECK(crypto.getWallet() == "bad crypto wallet");
    CHECK(crypto.commision(100) == 6);
}

TEST_CASE("Order") {
    Order order1, order2, order3;

    CardPayment card("Dymok", "533533533");
    CashPayment cash("Dymok");
    CryptoPayment crypto("Dymok", "cool crypto wallet");

    order1.setPayment(card);
    order2.setPayment(cash);
    order3.setPayment(crypto);

    Order order4;

    order1.add_item("1", 1);
    order2.add_item("2", 2);
    order3.add_item("3", 3);
    order1.add_item("big tomato", 1000);
    order2.add_item("huge tomato", 10000);
    order3.add_item("small potato", 4);
    order4.add_item("VERY VERY HUGE POTATO", 1000000);

    CHECK(order1.subtotal() == 1001);
    CHECK(order2.subtotal() == 10002);
    CHECK(order3.subtotal() == 7);
    CHECK(order4.subtotal() == 1000000);
    CHECK(order1.total() == 1021.02);
    CHECK(order2.total() == 10002);
    CHECK(order3.total() == 12.07);
    CHECK_THROWS(order4.total());
    CHECK(order1.getPayment() == &card);
    CHECK(order2.getPayment() == &cash);
    CHECK(order3.getPayment() == &crypto);
    CHECK(order4.getPayment() == nullptr);
    CHECK_THROWS(order4.total());
}


