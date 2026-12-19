#ifndef ORDER_H
#define ORDER_H

#include "payment.h"
#include <vector>

class Order {
public:

    Order();

    Order(Payment & payment);

    ~Order();

    void add_item(std::string & name, double price);

    void add_item(std::string && name, double price);

    double subtotal();

    double total();

    std::string receipt();

    Payment* getPayment();
    
    void setPayment(Payment & _payment);


private:

    struct Item {
        std::string name;
        double price;

        Item(std::string & name, double price);

        Item(std::string && name, double price);
    };

    std::vector<Item> items;

    Payment* payment = nullptr;

};


#endif
