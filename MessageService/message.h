#ifndef MESSAGE_H
#define MESSAGE_H
#include "user.h"
#include "message_service.h"
#include <string>

enum messageType {
    letter,
    email,
};

class User;

class Message {
protected:
    User* sender;
    User* recipient;
    std::string text;

public:

    Message(User& sender, User& recipient, std::string text);

    User* getSender();

    void setSender(User& user);

    User* getRecipient();

    void setRecipient(User& user);

    std::string getText();

    void setText(std::string & str);

    void setText(std::string && str);

    virtual messageType type() = 0;
    
    virtual int cost() = 0;

    virtual ~Message() = default;
};

#endif