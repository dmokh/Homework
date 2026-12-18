#include "email.h"

Email::Email(User& sender, User& recipient, std::string & text, std::string & subject, int cost) 
: subject(subject), Cost(cost), Message(sender, recipient, text) {
    
}

Email::Email(User& sender, User& recipient, std::string && text, std::string & subject, int cost) 
: subject(subject), Cost(cost), Message(sender, recipient, text) {
    
}

Email::Email(User& sender, User& recipient, std::string & text, std::string && subject, int cost) 
: subject(subject), Cost(cost), Message(sender, recipient, text) {
    
}

Email::Email(User& sender, User& recipient, std::string && text, std::string && subject, int cost) 
: subject(subject), Cost(cost), Message(sender, recipient, text) {
    
}

Email::~Email() {

}

std::string Email::getSubject()
{
    return subject;
}

void Email::setSubject(std::string & str) {
    subject = str;
}

void Email::setSubject(std::string && str) {
    subject = str;
}

std::string Email::preview()
{
    std::string res = subject;
    if (text.size() < preview_size) {
        res += text;
    } else {
        res += text.substr(0, 20);
        res += "...";
    }
    return res;
}

messageType Email::type() {
    return messageType::email;
}

int Email::cost() {
    return Cost;
}

