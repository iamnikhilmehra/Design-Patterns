/*
Facade (Structural)

Gives one simple entry point to a complex set of subsystems.
The client calls placeOrder(); the facade talks to inventory, payment,
invoice and notification in the right order.

Use when: a workflow spans many services and every client would otherwise
repeat the same orchestration (checkout, booking, video conversion).

Facade vs Adapter: Adapter makes ONE incompatible interface fit an expected one.
Facade SIMPLIFIES many interfaces behind a new one.

               Client
                 |
            OrderFacade
     /        |         |          \
Inventory  Payment   Invoice   Notification
*/

#include <iostream>
#include <string>
using namespace std;

class InventoryService {
public:
    bool isAvailable(string productId) {
        cout << "Inventory: checking " << productId << endl;
        return productId != "OUT_OF_STOCK";
    }
    void reserve(string productId) {
        cout << "Inventory: reserved " << productId << endl;
    }
};

class PaymentService {
public:
    bool pay(string userId, double amount) {
        cout << "Payment: charged Rs " << amount << " to " << userId << endl;
        return true;
    }
};

class InvoiceService {
public:
    void generateInvoice(string userId, string productId, double amount) {
        cout << "Invoice: generated for " << userId << ", " << productId << ", Rs " << amount << endl;
    }
};

class NotificationService {
public:
    void notify(string userId, string message) {
        cout << "Notification to " << userId << ": " << message << endl;
    }
};

class OrderFacade {
private:
    InventoryService inventoryService;
    PaymentService paymentService;
    InvoiceService invoiceService;
    NotificationService notificationService;

public:
    bool placeOrder(string userId, string productId, double amount) {
        if (!inventoryService.isAvailable(productId)) {
            notificationService.notify(userId, "Sorry, " + productId + " is out of stock");
            return false;
        }

        inventoryService.reserve(productId);

        if (!paymentService.pay(userId, amount)) {
            notificationService.notify(userId, "Payment failed");
            return false;
        }

        invoiceService.generateInvoice(userId, productId, amount);
        notificationService.notify(userId, "Order placed for " + productId);
        return true;
    }
};

int main() {
    OrderFacade orderFacade;

    // client makes one call instead of coordinating four services
    orderFacade.placeOrder("nikhil", "KINDLE", 9999);

    cout << endl;

    orderFacade.placeOrder("nikhil", "OUT_OF_STOCK", 500);

    return 0;
}
