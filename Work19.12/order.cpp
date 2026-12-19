#include "order.h"
#include <stdexcept>

Order::Order() : payment(nullptr) {

}

Order::Order(Payment & payment) : payment(&payment) {
    
}

Order::~Order() {

}

void Order::add_item(std::string &name, double price)
{
    items.push_back(Order::Item(name, price));
}

void Order::add_item(std::string && name, double price) {
    items.push_back(Order::Item(name, price));
}

double Order::subtotal() {
    double sum = 0;
    for (Order::Item item : items) {
        sum += item.price;
    }
    return sum;
}

double Order::total() {
    if (payment == nullptr) {
        throw std::runtime_error("It's unable to count commision, in case of payment is nullptr");
    }
    return payment->commision(subtotal()) + subtotal();
}



std::string Order::receipt()
{
    if (payment == nullptr) {
        throw std::runtime_error("It's unable to write a receipt, in case of payment is nullptr");
    }
    return "Покупатель: " + payment->getOwner() + ", метод оплаты: " + payment->getName() + 
    ", стоимость покупки: " + std::to_string(subtotal()) + ", итоговая стоимость покупки: " + std::to_string(total());
}

Payment *Order::getPayment() {
    return payment;
}

void Order::setPayment(Payment & _payment) {
    payment = &_payment;
}

Order::Item::Item(std::string & name, double price) 
: name(name), price(price) {

}

Order::Item::Item(std::string && name, double price) 
: name(name), price(price) {

}