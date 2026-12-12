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
- Thread safety: use CopyOnWriteArrayList if observers (un)subscribe while notifying.
- At scale this becomes a message queue / pub-sub (Kafka, SNS) so the subject
  doesn't block on slow observers.
*/

import java.util.*;

interface StockObserver {
    void update(String productName, int stock);
}

class Product {
    private final String name;
    private int stock;
    private final List<StockObserver> observers = new ArrayList<>();

    public Product(String name) {
        this.name = name;
        this.stock = 0;
    }

    public void subscribe(StockObserver observer) {
        observers.add(observer);
    }

    public void unsubscribe(StockObserver observer) {
        observers.remove(observer);
    }

    public void setStock(int newStock) {
        boolean wasOutOfStock = (stock == 0);
        stock = newStock;
        if (wasOutOfStock && stock > 0) { // only notify on "back in stock"
            notifyAllObservers();
        }
    }

    private void notifyAllObservers() {
        for (StockObserver observer : observers) {
            observer.update(name, stock);
        }
    }
}

class EmailAlert implements StockObserver {
    private final String email;

    public EmailAlert(String email) {
        this.email = email;
    }

    @Override
    public void update(String productName, int stock) {
        System.out.println("Email to " + email + ": " + productName + " is back in stock (" + stock + " left)");
    }
}

class MobileAppAlert implements StockObserver {
    private final String userId;

    public MobileAppAlert(String userId) {
        this.userId = userId;
    }

    @Override
    public void update(String productName, int stock) {
        System.out.println("Push to " + userId + ": " + productName + " available now!");
    }
}

class Main {
    public static void main(String[] args) {
        Product kindle = new Product("Kindle Paperwhite");

        StockObserver nikhilEmail = new EmailAlert("nikhil@gmail.com");
        StockObserver nikhilApp = new MobileAppAlert("nikhil_app");
        StockObserver rahulEmail = new EmailAlert("rahul@gmail.com");

        kindle.subscribe(nikhilEmail);
        kindle.subscribe(nikhilApp);
        kindle.subscribe(rahulEmail);

        kindle.setStock(10); // all 3 notified

        System.out.println();
        kindle.setStock(0);
        kindle.unsubscribe(rahulEmail);
        kindle.setStock(5);  // only nikhil's 2 alerts
    }
}
