/*
Chain of Responsibility (Behavioral)

Passes a request along a chain of handlers. Each handler either handles it
(fully or partly) and/or passes it to the next one. The sender doesn't know
which handler will process it.

Use when: ATM cash dispensing (2000 -> 500 -> 100), leave/expense approval
(manager -> director -> CEO), logging levels, middleware / servlet filters
(auth -> rate limit -> validation -> controller), support ticket escalation.

ATM example:
   Rs2000Handler --next--> Rs500Handler --next--> Rs100Handler
   Each handler gives as many of its notes as possible, then passes the rest on.

Note: the ATM first checks canDispense() along the chain, so it never gives
out a partial amount and then fails halfway.
*/

#include <iostream>
using namespace std;

class CashHandler {
protected:
    int noteValue;
    int notesAvailable;
    CashHandler* next = nullptr;

public:
    CashHandler(int noteValue, int notesAvailable) {
        this->noteValue = noteValue;
        this->notesAvailable = notesAvailable;
    }

    CashHandler* setNext(CashHandler* next) {
        this->next = next;
        return next; // lets you chain: a->setNext(b)->setNext(c)
    }

    // dry run: can the chain pay this amount with the notes it has?
    bool canDispense(int amount) {
        int notes = min(amount / noteValue, notesAvailable);
        int remaining = amount - notes * noteValue;
        if (remaining == 0) return true;
        if (next == nullptr) return false;
        return next->canDispense(remaining);
    }

    void dispense(int amount) {
        int notes = min(amount / noteValue, notesAvailable);
        if (notes > 0) {
            notesAvailable -= notes;
            cout << "  " << notes << " x Rs " << noteValue << endl;
        }
        int remaining = amount - notes * noteValue;
        if (remaining > 0 && next != nullptr) {
            next->dispense(remaining);
        }
    }

    virtual ~CashHandler() = default;
};

class ATM {
private:
    CashHandler* chain;

public:
    ATM(CashHandler* chain) {
        this->chain = chain;
    }

    void withdraw(int amount) {
        cout << "Withdraw Rs " << amount << ":" << endl;
        if (amount <= 0 || amount % 100 != 0) {
            cout << "  Amount must be a positive multiple of 100" << endl;
            return;
        }
        if (!chain->canDispense(amount)) {
            cout << "  Cannot dispense this amount with available notes" << endl;
            return;
        }
        chain->dispense(amount);
    }
};

int main() {
    CashHandler rs2000(2000, 2);
    CashHandler rs500(500, 4);
    CashHandler rs100(100, 10);

    rs2000.setNext(&rs500)->setNext(&rs100);

    ATM atm(&rs2000);
    atm.withdraw(4700);   // 2 x 2000, 1 x 500, 2 x 100
    atm.withdraw(3400);   // only 3 x 500 + 8 x 100 = 2300 left -> rejected, nothing dispensed
    atm.withdraw(1800);   // 3 x 500, 3 x 100
    atm.withdraw(250);    // not a multiple of 100

    return 0;
}
