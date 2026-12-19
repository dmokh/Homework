#ifndef CASH_PAYMENT_H
#define CASH_PAYMENT_H

#include "payment.h"

class CashPayment : public Payment {
public:
    
    CashPayment(std::string & _owner);

    CashPayment(std::string && _owner);

    ~CashPayment();
    
    double commision(double amount) override;


private:


};


#endif