/*
Mediator (Behavioral)

Objects don't talk to each other directly. They talk to one mediator, and the
mediator decides who gets the message. Many-to-many links become one-to-many.

Use when: chat rooms / group chats, air traffic control (planes talk to the
tower, not each other), UI dialogs where widgets affect each other,
auction systems.

Without mediator: every user holds references to every other user (n*(n-1) links).
With mediator:    every user holds one reference, to the chat room.

        User1   User2   User3
           \      |      /
            ChatRoom (Mediator)

Mediator vs Observer: Observer = one subject broadcasts to subscribers.
Mediator = a central object coordinates two-way communication between peers
and can hold rules (private messages, blocking, muting).
*/

import java.util.*;

interface ChatMediator {
    void join(User user);
    void sendMessage(String from, String message);
    void sendPrivate(String from, String to, String message);
}

class User {
    private final String name;
    private final ChatMediator chatRoom;

    public User(String name, ChatMediator chatRoom) {
        this.name = name;
        this.chatRoom = chatRoom;
    }

    public String getName() { return name; }

    // user only knows the mediator, never other users
    public void send(String message) { chatRoom.sendMessage(name, message); }
    public void sendPrivate(String to, String message) { chatRoom.sendPrivate(name, to, message); }

    public void receive(String from, String message) {
        System.out.println("  " + name + " got from " + from + ": " + message);
    }
}

class ChatRoom implements ChatMediator {
    private final Map<String, User> users = new LinkedHashMap<>(); // keeps join order

    @Override
    public void join(User user) {
        users.put(user.getName(), user);
        System.out.println(user.getName() + " joined the room");
    }

    @Override
    public void sendMessage(String from, String message) {
        System.out.println(from + " -> everyone: " + message);
        for (User user : users.values()) {
            if (!user.getName().equals(from)) user.receive(from, message);
        }
    }

    @Override
    public void sendPrivate(String from, String to, String message) {
        System.out.println(from + " -> " + to + " (private): " + message);
        User receiver = users.get(to);
        if (receiver == null) {
            System.out.println("  " + to + " is not in the room");
            return;
        }
        receiver.receive(from, message);
    }
}

class Main {
    public static void main(String[] args) {
        ChatRoom room = new ChatRoom();

        User nikhil = new User("Nikhil", room);
        User aman = new User("Aman", room);
        User priya = new User("Priya", room);

        room.join(nikhil);
        room.join(aman);
        room.join(priya);

        nikhil.send("LLD mock at 9 pm?");
        priya.sendPrivate("Nikhil", "I'll join, send the link");
        aman.sendPrivate("Rahul", "hello?");
    }
}
