#include "message.h"

Message::Message(User& sender, User& recipient, std::string text) 
: sender(&sender), recipient(&recipient), text(text) {

}

User* Message::getSender() {
    return sender;
}

void Message::setSender(User & user) {
    sender = &user;
}

User* Message::getRecipient() {
    return recipient;
}

void Message::setRecipient(User & user) {
    recipient = &user;
}

std::string Message::getText() {
    return text;
}

void Message::setText(std::string & str) {
    text = str;
}

void Message::setText(std::string && str) {
    text = str;
}

