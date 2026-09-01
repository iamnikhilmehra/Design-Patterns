#include <iostream>
using namespace std;

class Notification {
public:
    virtual void send() {
        cout << "Notification Sent\n";
    }

    virtual ~Notification() = default;
};

class TextNotification : public Notification {
public:
    void send() override {
        cout << "Text Notification Sent\n";
    }
};

class WhatsappNotification : public Notification {
public:
    void send() override {
        cout << "Whatsapp Notification Sent\n";
    }
};

int main() {
    Notification* notification = new TextNotification();

    notification->send();

    delete notification;

    return 0;
}
