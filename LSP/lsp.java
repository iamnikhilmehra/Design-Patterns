class Notification {
    public void send() {
        System.out.println("Notification Sent");
    }
}

class TextNotification extends Notification {
    @Override
    public void send() {
        System.out.println("Text Notification Sent");
    }
}

class WhatsappNotification extends Notification {
    @Override
    public void send() {
        System.out.println("Whatsapp Notification Sent");
    }
}

public class Main {

    public static void main(String[] args) {

        Notification notification = new TextNotification();
        notification.send();

        notification = new WhatsappNotification();
        notification.send();
    }
}
