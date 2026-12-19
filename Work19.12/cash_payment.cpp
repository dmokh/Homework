#include "cash_payment.h"

CashPayment::CashPayment(std::string &_owner)
: Payment(_owner, Payment::paymentType::cash) {

}

CashPayment::CashPayment(std::string &&_owner) 
: Payment(_owner, Payment::paymentType::cash) {

}

CashPayment::~CashPayment() {

}

double CashPayment::commision(double amount) {
    return 0.0;
}


