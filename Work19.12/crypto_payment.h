#ifndef CRYPTO_PAYMENT_H
#define CRYPTO_PAYMENT_H

#include "payment.h"

class CryptoPayment : public Payment {
public:
    
    CryptoPayment(std::string & _owner, std::string & _wallet);

    CryptoPayment(std::string && _owner, std::string & _wallet);

    CryptoPayment(std::string & _owner, std::string && _wallet);

    CryptoPayment(std::string && _owner, std::string && _wallet);

    ~CryptoPayment();
    
    double commision(double amount) override;

    std::string getWallet();

    void setWallet(std::string & str);

    void setWallet(std::string && str);


private:
    std::string wallet;


};


#endif