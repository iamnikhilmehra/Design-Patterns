/*
Observer (Behavioral)

One-to-many dependency: when the subject's state changes, all registered
observers are notified automatically. Subject knows observers only by interface.

Use when: "notify me when back in stock", stock price alerts, YouTube channel
subscribers, event listeners, pub-sub between modules.

   Product (Subject) ---has many---> StockObserver
   subscribe / unsubscribe             /         \
   setStock() -> notifyAll()      EmailAlert   MobileAppAlert

Interview follow-ups:
- Push vs pull: here the subject pushes (product, stock) to observers.
- At scale this becomes a message queue / pub-sub (Kafka, SNS) so the subject
  doesn't block on slow observers.
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class StockObserver {
public:
    virtual void update(string productName, int stock) = 0;
    virtual ~StockObserver() = default;
};

class Product {
private:
    string name;
    int stock;
    vector<StockObserver*> observers;

    void notifyAll() {
        for (StockObserver* observer : observers) {
            observer->update(name, stock);
        }
    }

public:
    Product(string name) {
        this->name = name;
        this->stock = 0;
    }

    void subscribe(StockObserver* observer) {
        observers.push_back(observer);
    }

    void unsubscribe(StockObserver* observer) {
        observers.erase(remove(observers.begin(), observers.end(), observer), observers.end());
    }

    void setStock(int newStock) {
        bool wasOutOfStock = (stock == 0);
        stock = newStock;
        if (wasOutOfStock && stock > 0) { // only notify on "back in stock"
            notifyAll();
        }
    }
};

class EmailAlert : public StockObserver {
private:
    string email;

public:
    EmailAlert(string email) {
        this->email = email;
    }

    void update(string productName, int stock) override {
        cout << "Email to " << email << ": " << productName << " is back in stock (" << stock << " left)" << endl;
    }
};

class MobileAppAlert : public StockObserver {
private:
    string userId;

public:
    MobileAppAlert(string userId) {
        this->userId = userId;
    }

    void update(string productName, int stock) override {
        cout << "Push to " << userId << ": " << productName << " available now!" << endl;
    }
};

int main() {
    Product kindle("Kindle Paperwhite");

    EmailAlert nikhilEmail("nikhil@gmail.com");
    MobileAppAlert nikhilApp("nikhil_app");
    EmailAlert rahulEmail("rahul@gmail.com");

    kindle.subscribe(&nikhilEmail);
    kindle.subscribe(&nikhilApp);
    kindle.subscribe(&rahulEmail);

    kindle.setStock(10); // all 3 notified

    cout << endl;
    kindle.setStock(0);
    kindle.unsubscribe(&rahulEmail);
    kindle.setStock(5);  // only nikhil's 2 alerts

    return 0;
}
