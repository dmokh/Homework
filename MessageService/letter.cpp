#include "letter.h"

Letter::Letter(User & sender, User & recipient, std::string & text, std::string & address, int cost) 
: address(address), Cost(cost), Message(sender, recipient, text) {

}

Letter::Letter(User & sender, User & recipient, std::string && text, std::string & address, int cost) 
: address(address), Cost(cost), Message(sender, recipient, text) {
    
}

Letter::Letter(User & sender, User & recipient, std::string & text, std::string && address, int cost) 
: address(address), Cost(cost), Message(sender, recipient, text) {
    
}

Letter::Letter(User & sender, User & recipient, std::string && text, std::string && address, int cost) 
: address(address), Cost(cost), Message(sender, recipient, text) {
    
}

Letter::~Letter() {

}

std::string Letter::getAddress() {
    return address;
}

void Letter::setAddress(std::string & str) {
    address = str;
}

void Letter::setAddress(std::string && str) {
    address = str;
}

messageType Letter::type() {
    return messageType::letter;
}

int Letter::cost() {
    return Cost;
}
