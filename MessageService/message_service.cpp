#include "message_service.h"
#include <stdexcept>

MessageService::MessageService() {
    
}

MessageService::~MessageService() {
    
}

void MessageService::enqueue(Message &message)
{
    if (!users[message.getSender()]) {
        throw std::runtime_error("Sender is not registered");
    }
    
    message_queue.push(&message);
    total += message.cost();
}

void MessageService::registerNewUser(User & user) {
    if (users[&user]) {
        return;
    }
    users[&user] = true;
}

void MessageService::unregisterUser(User & user) {
    if (!users[&user]) {
        throw std::runtime_error("Attempt to unregister not registered user");
    }
    users[&user] = false;
}

int MessageService::pending_count() {
    return static_cast<int>(message_queue.size());
}

int MessageService::total_cost() {
    return total;
}

void MessageService::deliver_next() {
    if (message_queue.empty()) {
        return;
    }
    Message * next_message = message_queue.front();
    User * reciptient = next_message->getRecipient();
    if (reciptient->getService() != this) {
        throw std::runtime_error("Recipient is not registered in service");
    }
    reciptient->recieve(*next_message);
    total -= next_message->cost();
    message_queue.pop();
}
