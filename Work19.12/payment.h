#ifndef PAYMENT_H
#define PAYMENT_H
#include <string>



class Payment {
public:
    enum paymentType {
        card, 
        cash, 
        crypto
    };

    Payment(std::string & _owner, paymentType _name);

    Payment(std::string && _owner, paymentType _name);

    virtual ~Payment() = default;

    virtual double commision(double amount) = 0;

    std::string getOwner();

    void setOwner(std::string & str);

    void setOwner(std::string && str);

    std::string getName();

private:
    std::string owner;
    paymentType name;

};


#endif