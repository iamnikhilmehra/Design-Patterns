/*
Liskov Substitution Principle (LSP)

Objects of a subclass must be usable anywhere the base class is expected,
without the caller noticing or breaking.

A subclass breaks LSP when it:
- throws for a method the base class supports
- needs stronger input rules (preconditions) than the base class
- gives weaker guarantees about its result (postconditions)

Just overriding a method is not enough to show LSP. What matters is that
notifyUser() below works for every subclass without knowing which one it got.
*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

/*
// LSP VIOLATION
class Notification {
public:
    virtual void send(string message) { cout << "Notification: " << message << "\n"; }
    virtual ~Notification() = default;
};

// A "do not disturb" notification can't actually send, so it throws.
// Every caller of Notification::send() now has to special-case it -> not substitutable.
class DoNotDisturbNotification : public Notification {
public:
    void send(string message) override {
        throw runtime_error("User is in DND, cannot send");
    }
};
*/

// LSP FOLLOWED
class Notification {
public:
    // contract: delivers the message (or queues it), never throws for a valid message
    virtual void send(const string& message) {
        cout << "Notification Sent: " << message << "\n";
    }

    virtual ~Notification() = default;
};

class TextNotification : public Notification {
public:
    void send(const string& message) override {
        cout << "Text Notification Sent: " << message << "\n";
    }
};

class WhatsappNotification : public Notification {
public:
    void send(const string& message) override {
        cout << "Whatsapp Notification Sent: " << message << "\n";
    }
};

// DND handled inside the contract: the message is queued, not rejected
class DoNotDisturbNotification : public Notification {
    vector<string> queued;

public:
    void send(const string& message) override {
        queued.push_back(message);
        cout << "DND on, queued for later: " << message << "\n";
    }
};

// client code depends only on the base class
void notifyUser(Notification& notification) {
    notification.send("Your order has shipped");
}

int main() {
    TextNotification text;
    WhatsappNotification whatsapp;
    DoNotDisturbNotification dnd;

    notifyUser(text);
    notifyUser(whatsapp);
    notifyUser(dnd); // substitutes cleanly, no special-casing in notifyUser()

    return 0;
}
