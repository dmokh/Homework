#ifndef EMAIL_H
#define EMAIL_H
#include "message.h"
#include <string>

class Email : public Message {
private:
    std::string subject;
    const std::size_t preview_size = 20;
    int Cost = 0;

public:
    Email(User& sender, User& recipient, std::string & text, std::string & subject, int cost);

    Email(User& sender, User& recipient, std::string && text, std::string & subject, int cost);

    Email(User& sender, User& recipient, std::string & text, std::string && subject, int cost);

    Email(User& sender, User& recipient, std::string && text, std::string && subject, int cost);

    ~Email();

    std::string getSubject();

    void setSubject(std::string & str);

    void setSubject(std::string && str);

    std::string preview();

    messageType type() override;

    int cost() override;
};


#endif