#ifndef USER_H
#define USER_H
#include "message.h"
#include "message_service.h"
#include <vector>
#include <string>

class Message;

class MessageService;

class User {
private:
    std::string name;
    std::vector<Message*> inbox;
    MessageService * service = nullptr;


public:
    
    User(std::string & name);

    User(std::string && name);

    ~User();

    std::string getName();

    void setName(std::string & str);

    void setName(std::string && str);

    void recieve(Message& message);

    void register_in(MessageService & ms);

    MessageService* getService();

    void send_message(Message& message);

    int inbox_size();

    Message* get_last_message();

};


#endif
