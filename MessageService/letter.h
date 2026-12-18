#ifndef LETTER_H
#define LETTER_H
#include "user.h"
#include "message.h"
#include <string>

class Letter : public Message {
private:
    std::string address;
    int Cost;

public:

    Letter(User & sender, User & recipient, std::string & text, std::string & address, int cost);

    Letter(User & sender, User & recipient, std::string && text, std::string & address, int cost);

    Letter(User & sender, User & recipient, std::string & text, std::string && address, int cost);

    Letter(User & sender, User & recipient, std::string && text, std::string && address, int cost);

    ~Letter();

    std::string getAddress();

    void setAddress(std::string & str);

    void setAddress(std::string && str);

    messageType type();

    int cost();
};


#endif