#include "crypto_payment.h"

CryptoPayment::CryptoPayment(std::string & _owner, std::string & _wallet) 
: Payment(_owner, Payment::paymentType::crypto), wallet(_wallet) {

}

CryptoPayment::CryptoPayment(std::string && _owner, std::string & _wallet) 
: Payment(_owner, Payment::paymentType::crypto), wallet(_wallet) {
    
}

CryptoPayment::CryptoPayment(std::string & _owner, std::string && _wallet) 
: Payment(_owner, Payment::paymentType::crypto), wallet(_wallet) {
    
}

CryptoPayment::CryptoPayment(std::string && _owner, std::string && _wallet) 
: Payment(_owner, Payment::paymentType::crypto), wallet(_wallet) {
    
}

CryptoPayment::~CryptoPayment() {
}

double CryptoPayment::commision(double amount) {
    return amount * 0.01 + 5.0;
}

std::string CryptoPayment::getWallet()
{
    return wallet;
}

void CryptoPayment::setWallet(std::string &str) {
    wallet = str;
}

void CryptoPayment::setWallet(std::string &&str) {
    wallet = str;
}
