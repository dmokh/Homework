#ifndef CARD_PAYMENT_H
#define CARD_PAYMENT_H

#include "payment.h"

class CardPayment : public Payment {
public:
    
    CardPayment(std::string & _owner, std::string & _card_number);

    CardPayment(std::string && _owner, std::string & _card_number);

    CardPayment(std::string & _owner, std::string && _card_number);

    CardPayment(std::string && _owner, std::string && _card_number);

    ~CardPayment();
    
    double commision(double amount) override;

    std::string getCardNumber();

    void setCardNumber(std::string & str);

    void setCardNumber(std::string && str);


private:
    std::string card_number;


};


#endif