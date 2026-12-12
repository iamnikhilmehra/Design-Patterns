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

// Implementation hierarchy
interface MessageSender {
    void sendMessage(String to, String message);
}

class SmsSender implements MessageSender {
    @Override
    public void sendMessage(String to, String message) {
        System.out.println("[SMS to " + to + "] " + message);
    }
}

class EmailSender implements MessageSender {
    @Override
    public void sendMessage(String to, String message) {
        System.out.println("[Email to " + to + "] " + message);
    }
}

// Abstraction hierarchy
abstract class Notification {
    protected final MessageSender sender; // the bridge

    public Notification(MessageSender sender) {
        this.sender = sender;
    }

    public abstract void notify(String to);
}

class OtpNotification extends Notification {
    private final String otp;

    public OtpNotification(MessageSender sender, String otp) {
        super(sender);
        this.otp = otp;
    }

    @Override
    public void notify(String to) {
        sender.sendMessage(to, "Your OTP is " + otp + ". Valid for 5 minutes.");
    }
}

class PromoNotification extends Notification {
    private final String offer;

    public PromoNotification(MessageSender sender, String offer) {
        super(sender);
        this.offer = offer;
    }

    @Override
    public void notify(String to) {
        sender.sendMessage(to, "Limited time: " + offer + "! Reply STOP to opt out.");
    }
}

class Main {
    public static void main(String[] args) {
        MessageSender sms = new SmsSender();
        MessageSender email = new EmailSender();

        new OtpNotification(sms, "4821").notify("+91-98xxxxxx10");
        new OtpNotification(email, "4821").notify("nikhil@gmail.com");
        new PromoNotification(email, "50% off on Kindle").notify("nikhil@gmail.com");

        // adding WhatsappSender = 1 new class, every notification type can use it immediately
    }
}
