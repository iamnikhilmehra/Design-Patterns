/*
Liskov Substitution Principle (LSP)

Objects of a subclass must be usable anywhere the base class is expected,
without the caller noticing or breaking.

A subclass breaks LSP when it:
- throws for a method the base class supports
- needs stronger input rules (preconditions) than the base class
- gives weaker guarantees about its result (postconditions)

Just overriding a method is not enough to show LSP. What matters is that
notifyUser() below works for every subclass without knowing which one it got.
*/

import java.util.*;

/*
// LSP VIOLATION
class Notification {
    public void send(String message) { System.out.println("Notification: " + message); }
}

// A "do not disturb" notification can't actually send, so it throws.
// Every caller of Notification.send() now has to special-case it -> not substitutable.
class DoNotDisturbNotification extends Notification {
    @Override
    public void send(String message) {
        throw new UnsupportedOperationException("User is in DND, cannot send");
    }
}
*/

// LSP FOLLOWED
class Notification {
    // contract: delivers the message (or queues it), never throws for a valid message
    public void send(String message) {
        System.out.println("Notification Sent: " + message);
    }
}

class TextNotification extends Notification {
    @Override
    public void send(String message) {
        System.out.println("Text Notification Sent: " + message);
    }
}

class WhatsappNotification extends Notification {
    @Override
    public void send(String message) {
        System.out.println("Whatsapp Notification Sent: " + message);
    }
}

// DND handled inside the contract: the message is queued, not rejected
class DoNotDisturbNotification extends Notification {
    private final List<String> queued = new ArrayList<>();

    @Override
    public void send(String message) {
        queued.add(message);
        System.out.println("DND on, queued for later: " + message);
    }
}

class Main {

    // client code depends only on the base class
    static void notifyUser(Notification notification) {
        notification.send("Your order has shipped");
    }

    public static void main(String[] args) {
        notifyUser(new TextNotification());
        notifyUser(new WhatsappNotification());
        notifyUser(new DoNotDisturbNotification()); // substitutes cleanly, no special-casing
    }
}
