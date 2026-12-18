#ifndef MESSAGE_SERVICE_H
#define MESSAGE_SERVICE_H
#include "message.h"
#include <queue>
#include <map>
#include <string>

class Message; 

class User;

class MessageService {
private:
    std::queue<Message*> message_queue;
    std::map<User*, bool> users;
    int total = 0;

public:

    MessageService();

    ~MessageService();

    void enqueue(Message & message);

    void registerNewUser(User & user);

    void unregisterUser(User & user);

    int pending_count();

    int total_cost();

    void deliver_next();
};

#endif