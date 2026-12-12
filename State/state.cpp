/*
State (Behavioral)

An object changes its behaviour when its internal state changes. Each state
is its own class; the context delegates every action to the current state,
and states decide the next state.

Use when: an object has clear states and the same action behaves differently
in each one: vending machine, ATM, order lifecycle, traffic light, elevator.
Replaces `switch(state)` repeated inside every method.

Vending machine:
   Idle --insertCoin--> HasCoin --selectProduct--> (dispense) --> Idle
    ^                      |
    +------refund----------+
   any state --stock becomes 0--> SoldOut

State vs Strategy: same structure. Strategy is picked by the CLIENT and states
don't know each other. In State, the states themselves trigger transitions.
*/

#include <iostream>
#include <string>
using namespace std;

class VendingMachine;

class State {
public:
    virtual void insertCoin(VendingMachine* machine, int amount) = 0;
    virtual void selectProduct(VendingMachine* machine) = 0;
    virtual void refund(VendingMachine* machine) = 0;
    virtual string name() = 0;
    virtual ~State() = default;
};

class IdleState : public State {
public:
    void insertCoin(VendingMachine* machine, int amount) override;
    void selectProduct(VendingMachine* machine) override { cout << "Insert coin first" << endl; }
    void refund(VendingMachine* machine) override { cout << "Nothing to refund" << endl; }
    string name() override { return "Idle"; }
};

class HasCoinState : public State {
public:
    void insertCoin(VendingMachine* machine, int amount) override;
    void selectProduct(VendingMachine* machine) override;
    void refund(VendingMachine* machine) override;
    string name() override { return "HasCoin"; }
};

class SoldOutState : public State {
public:
    void insertCoin(VendingMachine* machine, int amount) override {
        cout << "Sold out, returning Rs " << amount << endl;
    }
    void selectProduct(VendingMachine* machine) override { cout << "Sold out" << endl; }
    void refund(VendingMachine* machine) override { cout << "Nothing to refund" << endl; }
    string name() override { return "SoldOut"; }
};

// Context
class VendingMachine {
private:
    IdleState idleState;
    HasCoinState hasCoinState;
    SoldOutState soldOutState;
    State* currentState;
    int stock;
    int balance;
    int price;

public:
    VendingMachine(int stock, int price) {
        this->stock = stock;
        this->price = price;
        this->balance = 0;
        currentState = stock > 0 ? (State*)&idleState : (State*)&soldOutState;
    }

    // actions are delegated to the current state
    void insertCoin(int amount) { currentState->insertCoin(this, amount); }
    void selectProduct() { currentState->selectProduct(this); }
    void refund() { currentState->refund(this); }

    // used by states
    void setState(State* state) {
        cout << "  [" << currentState->name() << " -> " << state->name() << "]" << endl;
        currentState = state;
    }
    State* getIdleState() { return &idleState; }
    State* getHasCoinState() { return &hasCoinState; }
    State* getSoldOutState() { return &soldOutState; }

    void addBalance(int amount) { balance += amount; }
    int getBalance() { return balance; }
    void resetBalance() { balance = 0; }
    int getPrice() { return price; }
    int getStock() { return stock; }
    void dispense() {
        stock--;
        cout << "Dispensed 1 item, " << stock << " left" << endl;
    }
};

void IdleState::insertCoin(VendingMachine* machine, int amount) {
    machine->addBalance(amount);
    cout << "Inserted Rs " << amount << endl;
    machine->setState(machine->getHasCoinState());
}

void HasCoinState::insertCoin(VendingMachine* machine, int amount) {
    machine->addBalance(amount);
    cout << "Inserted Rs " << amount << ", balance Rs " << machine->getBalance() << endl;
}

void HasCoinState::selectProduct(VendingMachine* machine) {
    if (machine->getBalance() < machine->getPrice()) {
        cout << "Not enough money. Price Rs " << machine->getPrice()
             << ", balance Rs " << machine->getBalance() << endl;
        return;
    }

    int change = machine->getBalance() - machine->getPrice();
    machine->dispense();
    if (change > 0) cout << "Returning change Rs " << change << endl;
    machine->resetBalance();

    machine->setState(machine->getStock() > 0 ? machine->getIdleState() : machine->getSoldOutState());
}

void HasCoinState::refund(VendingMachine* machine) {
    cout << "Refunded Rs " << machine->getBalance() << endl;
    machine->resetBalance();
    machine->setState(machine->getIdleState());
}

int main() {
    VendingMachine machine(1, 20); // 1 item, Rs 20

    machine.selectProduct();   // Insert coin first
    machine.insertCoin(10);
    machine.selectProduct();   // not enough
    machine.insertCoin(20);
    machine.selectProduct();   // dispensed, change 10, -> SoldOut
    machine.insertCoin(10);    // sold out, returned

    return 0;
}
