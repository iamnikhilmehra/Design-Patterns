/*
Bridge (Structural)

Splits a class that varies in TWO independent ways into two hierarchies,
joined by composition (the "bridge").

Problem: notifications vary by TYPE (OTP, Promotional) and by CHANNEL (SMS, Email).
With inheritance you need OtpSms, OtpEmail, PromoSms, PromoEmail... (types x channels classes).
With Bridge you need types + channels classes, and each side can grow on its own.

   Abstraction (WHAT)                Implementation (HOW)
   Notification ----has-a----------> MessageSender
     /        \                        /        \
OtpNotification PromoNotification  SmsSender  EmailSender

Bridge vs Strategy: similar code. Strategy swaps one algorithm inside a class.
Bridge is a structural decision: BOTH sides are hierarchies that evolve separately.
*/

#include <iostream>
#include <string>
using namespace std;

// Implementation hierarchy
class MessageSender {
public:
    virtual void sendMessage(string to, string message) = 0;
    virtual ~MessageSender() = default;
};

class SmsSender : public MessageSender {
public:
    void sendMessage(string to, string message) override {
        cout << "[SMS to " << to << "] " << message << endl;
    }
};

class EmailSender : public MessageSender {
public:
    void sendMessage(string to, string message) override {
        cout << "[Email to " << to << "] " << message << endl;
    }
};

// Abstraction hierarchy
class Notification {
protected:
    MessageSender* sender; // the bridge

public:
    Notification(MessageSender* sender) {
        this->sender = sender;
    }

    virtual void notify(string to) = 0;
    virtual ~Notification() = default;
};

class OtpNotification : public Notification {
private:
    string otp;

public:
    OtpNotification(MessageSender* sender, string otp) : Notification(sender) {
        this->otp = otp;
    }

    void notify(string to) override {
        sender->sendMessage(to, "Your OTP is " + otp + ". Valid for 5 minutes.");
    }
};

class PromoNotification : public Notification {
private:
    string offer;

public:
    PromoNotification(MessageSender* sender, string offer) : Notification(sender) {
        this->offer = offer;
    }

    void notify(string to) override {
        sender->sendMessage(to, "Limited time: " + offer + "! Reply STOP to opt out.");
    }
};

int main() {
    SmsSender sms;
    EmailSender email;

    OtpNotification otpBySms(&sms, "4821");
    OtpNotification otpByEmail(&email, "4821");
    PromoNotification promoByEmail(&email, "50% off on Kindle");

    otpBySms.notify("+91-98xxxxxx10");
    otpByEmail.notify("nikhil@gmail.com");
    promoByEmail.notify("nikhil@gmail.com");

    // adding WhatsappSender = 1 new class, every notification type can use it immediately
    return 0;
}
