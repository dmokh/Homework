#include "order.h"
#include "card_payment.h"
#include "cash_payment.h"
#include "crypto_payment.h"
#include <iostream>

int main() {
    Order order;

    order.add_item("Apple", 100);
    order.add_item("Tomato", 50);
    order.add_item("Potato", 20);

    CardPayment card("Dymok", "533533533");
    CashPayment dollars("Dymok");
    CryptoPayment bitcoin("Dymok", "cool bitcoin wallet");

    order.setPayment(card);
    std::cout << order.receipt() << std::endl;
    
    order.setPayment(dollars);
    std::cout << order.receipt() << std::endl;

    order.setPayment(bitcoin);
    std::cout << order.receipt() << std::endl;


}
