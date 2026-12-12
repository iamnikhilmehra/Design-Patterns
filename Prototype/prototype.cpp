#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// Prototype
class EmailTemplate {
public:
    virtual EmailTemplate* clone() const = 0;

    virtual void setContent(string content) = 0;
    virtual void send(string to) = 0;

    virtual ~EmailTemplate() {}
};

// Concrete Prototype
class WelcomeEmail : public EmailTemplate {
private:
    string subject;
    string content;

public:
    WelcomeEmail() {
        subject = "Welcome to LLD Learning Series";
        content = "Hi, Thanks for joining us!";
    }

    EmailTemplate* clone() const override {
        return new WelcomeEmail(*this);
    }

    void setContent(string content) override {
        this->content = content;
    }

    void send(string to) override {
        cout << "Sending mail to " << to
             << " : [" << subject << "] : "
             << content << endl;
    }
};

// Registry
class EmailRegistry {
private:
    static unordered_map<string, EmailTemplate*> templates;

public:
    static EmailTemplate* getTemplate(string type) {

        if (templates.find(type) == templates.end()) {
            throw invalid_argument("Template not found");
        }

        return templates[type]->clone();
    }
};

// Register prototype
// A static object instead of `new WelcomeEmail()`: the heap version was never deleted (memory leak).
// It's defined before `templates` in this file, so it's constructed first.
static WelcomeEmail welcomePrototype;

unordered_map<string, EmailTemplate*> EmailRegistry::templates = {
    {"Welcome", &welcomePrototype}
};

int main() {

    EmailTemplate* email1 =
        EmailRegistry::getTemplate("Welcome");

    email1->setContent("Welcome to the SDE Batch!");
    email1->send("nikhil@gmail.com");

    delete email1;


    EmailTemplate* email2 =
        EmailRegistry::getTemplate("Welcome");

    email2->setContent("Welcome to the Backend Batch!");
    email2->send("john@gmail.com");

    delete email2;

    return 0;
}
