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

class InventoryService {
    public boolean isAvailable(String productId) {
        System.out.println("Inventory: checking " + productId);
        return !productId.equals("OUT_OF_STOCK");
    }

    public void reserve(String productId) {
        System.out.println("Inventory: reserved " + productId);
    }
}

class PaymentService {
    public boolean pay(String userId, double amount) {
        System.out.println("Payment: charged Rs " + amount + " to " + userId);
        return true;
    }
}

class InvoiceService {
    public void generateInvoice(String userId, String productId, double amount) {
        System.out.println("Invoice: generated for " + userId + ", " + productId + ", Rs " + amount);
    }
}

class NotificationService {
    public void notify(String userId, String message) {
        System.out.println("Notification to " + userId + ": " + message);
    }
}

class OrderFacade {
    private final InventoryService inventoryService = new InventoryService();
    private final PaymentService paymentService = new PaymentService();
    private final InvoiceService invoiceService = new InvoiceService();
    private final NotificationService notificationService = new NotificationService();

    public boolean placeOrder(String userId, String productId, double amount) {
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
}

class Main {
    public static void main(String[] args) {
        OrderFacade orderFacade = new OrderFacade();

        // client makes one call instead of coordinating four services
        orderFacade.placeOrder("nikhil", "KINDLE", 9999);

        System.out.println();

        orderFacade.placeOrder("nikhil", "OUT_OF_STOCK", 500);
    }
}
