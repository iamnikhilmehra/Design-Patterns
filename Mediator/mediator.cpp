/*
Mediator (Behavioral)

Objects don't talk to each other directly. They talk to one mediator, and the
mediator decides who gets the message. Many-to-many links become one-to-many.

Use when: chat rooms / group chats, air traffic control (planes talk to the
tower, not each other), UI dialogs where widgets affect each other,
auction systems.

Without mediator: every user holds references to every other user (n*(n-1) links).
With mediator:    every user holds one reference, to the chat room.

        User1   User2   User3
           \      |      /
            ChatRoom (Mediator)

Mediator vs Observer: Observer = one subject broadcasts to subscribers.
Mediator = a central object coordinates two-way communication between peers
and can hold rules (private messages, blocking, muting).
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

class User;

class ChatMediator {
public:
    virtual void join(User* user) = 0;
    virtual void sendMessage(string from, string message) = 0;
    virtual void sendPrivate(string from, string to, string message) = 0;
    virtual ~ChatMediator() = default;
};

class User {
private:
    string name;
    ChatMediator* chatRoom;

public:
    User(string name, ChatMediator* chatRoom) {
        this->name = name;
        this->chatRoom = chatRoom;
    }

    string getName() { return name; }

    // user only knows the mediator, never other users
    void send(string message) { chatRoom->sendMessage(name, message); }
    void sendPrivate(string to, string message) { chatRoom->sendPrivate(name, to, message); }

    void receive(string from, string message) {
        cout << "  " << name << " got from " << from << ": " << message << endl;
    }
};

class ChatRoom : public ChatMediator {
private:
    unordered_map<string, User*> users;
    vector<string> joinOrder; // keeps output order stable

public:
    void join(User* user) override {
        users[user->getName()] = user;
        joinOrder.push_back(user->getName());
        cout << user->getName() << " joined the room" << endl;
    }

    void sendMessage(string from, string message) override {
        cout << from << " -> everyone: " << message << endl;
        for (const string& name : joinOrder) {
            if (name != from) users[name]->receive(from, message);
        }
    }

    void sendPrivate(string from, string to, string message) override {
        cout << from << " -> " << to << " (private): " << message << endl;
        if (users.find(to) == users.end()) {
            cout << "  " << to << " is not in the room" << endl;
            return;
        }
        users[to]->receive(from, message);
    }
};

int main() {
    ChatRoom room;

    User nikhil("Nikhil", &room);
    User aman("Aman", &room);
    User priya("Priya", &room);

    room.join(&nikhil);
    room.join(&aman);
    room.join(&priya);

    nikhil.send("LLD mock at 9 pm?");
    priya.sendPrivate("Nikhil", "I'll join, send the link");
    aman.sendPrivate("Rahul", "hello?");

    return 0;
}
