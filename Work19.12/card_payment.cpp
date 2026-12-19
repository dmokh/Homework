#include "card_payment.h"

CardPayment::CardPayment(std::string & _owner, std::string & _card_number) 
: Payment(_owner, Payment::paymentType::card), card_number(_card_number)  {

}

CardPayment::CardPayment(std::string && _owner, std::string & _card_number) 
: Payment(_owner, Payment::paymentType::card), card_number(_card_number)  {

}

CardPayment::CardPayment(std::string & _owner, std::string && _card_number) 
: Payment(_owner, Payment::paymentType::card), card_number(_card_number)  {

}

CardPayment::CardPayment(std::string && _owner, std::string && _card_number) 
: Payment(_owner, Payment::paymentType::card), card_number(_card_number)  {

}

CardPayment::~CardPayment() {

}

double CardPayment::commision(double amount) {
    return amount * 0.02;
}

std::string CardPayment::getCardNumber() {
    return card_number;
}

void CardPayment::setCardNumber(std::string & str) {
    card_number = str;
}

void CardPayment::setCardNumber(std::string && str) {
    card_number = str;
}