/*
Command (Behavioral)

Wraps a request (an action + its receiver + its arguments) into an object.
Because the request is now an object, you can store it, queue it, log it,
and undo it.

Use when: undo/redo (editors), remote controls / smart home buttons,
job queues, macro recording, transactional operations.

   Invoker (RemoteControl) ---holds---> Command ---calls---> Receiver (Light, AC)
                                   execute() / undo()

The remote doesn't know what a Light or AC is. It only knows Command.
*/

#include <iostream>
#include <string>
#include <stack>
#include <unordered_map>
using namespace std;

// Receivers: the objects that actually do the work
class Light {
public:
    void on() { cout << "Light is ON" << endl; }
    void off() { cout << "Light is OFF" << endl; }
};

class AirConditioner {
private:
    int temperature = 24;

public:
    void setTemperature(int t) {
        temperature = t;
        cout << "AC set to " << temperature << " C" << endl;
    }
    int getTemperature() { return temperature; }
};

// Command interface
class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~Command() = default;
};

class LightOnCommand : public Command {
private:
    Light* light;

public:
    LightOnCommand(Light* light) { this->light = light; }
    void execute() override { light->on(); }
    void undo() override { light->off(); }
};

class LightOffCommand : public Command {
private:
    Light* light;

public:
    LightOffCommand(Light* light) { this->light = light; }
    void execute() override { light->off(); }
    void undo() override { light->on(); }
};

class SetTemperatureCommand : public Command {
private:
    AirConditioner* ac;
    int newTemperature;
    int previousTemperature = 0; // remembered so undo can restore it

public:
    SetTemperatureCommand(AirConditioner* ac, int newTemperature) {
        this->ac = ac;
        this->newTemperature = newTemperature;
    }
    void execute() override {
        previousTemperature = ac->getTemperature();
        ac->setTemperature(newTemperature);
    }
    void undo() override { ac->setTemperature(previousTemperature); }
};

// Invoker
class RemoteControl {
private:
    unordered_map<string, Command*> buttons;
    stack<Command*> history;

public:
    void setButton(string button, Command* command) {
        buttons[button] = command;
    }

    void press(string button) {
        if (buttons.find(button) == buttons.end()) {
            cout << "Button " << button << " not configured" << endl;
            return;
        }
        buttons[button]->execute();
        history.push(buttons[button]);
    }

    void undo() {
        if (history.empty()) {
            cout << "Nothing to undo" << endl;
            return;
        }
        cout << "Undo: ";
        history.top()->undo();
        history.pop();
    }
};

int main() {
    Light light;
    AirConditioner ac;

    LightOnCommand lightOn(&light);
    LightOffCommand lightOff(&light);
    SetTemperatureCommand acTo18(&ac, 18);

    RemoteControl remote;
    remote.setButton("1", &lightOn);
    remote.setButton("2", &lightOff);
    remote.setButton("3", &acTo18);

    remote.press("1");   // Light ON
    remote.press("3");   // AC 18
    remote.undo();       // AC back to 24
    remote.undo();       // Light OFF
    remote.undo();       // Nothing to undo

    return 0;
}
