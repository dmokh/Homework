#include "payment.h"

Payment::Payment(std::string & _owner, paymentType _name) : owner(_owner), name(_name) {

}

Payment::Payment(std::string && _owner, paymentType _name) : owner(_owner), name(_name) {

}

std::string Payment::getOwner()
{
    return owner;
}

void Payment::setOwner(std::string &str) {
    owner = str;
}

void Payment::setOwner(std::string &&str) {
    owner = str;
}

std::string Payment::getName() {
    switch (name)
    {
    case paymentType::card:
        return "card";
    case paymentType::cash:
        return "cash";
    case paymentType::crypto:
        return "crypto";
    default:
        return "";
    }
}

