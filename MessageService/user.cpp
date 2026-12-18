#include "user.h"
#include <stdexcept>

User::User(std::string & name) : name(name), inbox() {

};

User::User(std::string && name) : name(name), inbox() {

};

User::~User() {

}

std::string User::getName() {
    return name;
}

void User::setName(std::string & str) {
    name = str;
}

void User::setName(std::string && str) {
    name = str;
}

void User::recieve(Message & message) {
    if (message.getRecipient() != this) {
        throw std::runtime_error("Wrong recipient");
    }
    
    inbox.push_back(&message);
}

void User::register_in(MessageService & ms) {
    ms.registerNewUser(*this);
    if (service) {
        service->unregisterUser(*this);
    }
    service = &ms;
}

MessageService * User::getService() {
    return service;
}

void User::send_message(Message & message) {
    if (service == nullptr) {
        throw std::runtime_error("User not registered");
    }
    service->enqueue(message);
}

int User::inbox_size() {
    return static_cast<int>(inbox.size());
}

Message * User::get_last_message() {
    if (inbox.empty()) {
        throw std::runtime_error("Inbox is empty");
    }
    return inbox.back();
}
