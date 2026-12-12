/*
Memento (Behavioral)

Saves a snapshot of an object's internal state so it can be restored later,
WITHOUT exposing that state to the outside world (encapsulation is kept).

Three roles:
- Originator: the object whose state is saved (TextEditor). Creates and restores mementos.
- Memento:    the snapshot. Opaque to everyone except the originator.
- Caretaker:  stores mementos (History), never reads or changes them.

Use when: undo/redo, save points in games, rollback of a form/transaction,
"restore previous version" of a document.

Memento vs Command for undo:
- Command undo = run the inverse operation (needs an inverse for every action).
- Memento undo = restore a full snapshot (simple, but costs memory per snapshot).
*/

import java.util.*;

// Originator
class TextEditor {
    private StringBuilder content = new StringBuilder();
    private int cursor = 0;

    // Memento: static nested class with private fields, so only TextEditor can read them
    public static final class Memento {
        private final String content;
        private final int cursor;

        private Memento(String content, int cursor) {
            this.content = content;
            this.cursor = cursor;
        }
    }

    public void type(String text) {
        content.insert(cursor, text);
        cursor += text.length();
    }

    public void moveCursor(int position) {
        if (position >= 0 && position <= content.length()) cursor = position;
    }

    public Memento save() {
        return new Memento(content.toString(), cursor); // copy, not the live StringBuilder
    }

    public void restore(Memento memento) {
        content = new StringBuilder(memento.content);
        cursor = memento.cursor;
    }

    public void print() {
        System.out.println("\"" + content + "\" (cursor at " + cursor + ")");
    }
}

// Caretaker
class History {
    private final Deque<TextEditor.Memento> snapshots = new ArrayDeque<>();

    public void push(TextEditor.Memento memento) { snapshots.push(memento); }

    public boolean undo(TextEditor editor) {
        if (snapshots.isEmpty()) return false;
        editor.restore(snapshots.pop());
        return true;
    }
}

class Main {
    public static void main(String[] args) {
        TextEditor editor = new TextEditor();
        History history = new History();

        history.push(editor.save());
        editor.type("Hello");
        editor.print();

        history.push(editor.save());
        editor.type(" World");
        editor.print();

        history.push(editor.save());
        editor.moveCursor(5);
        editor.type(",");
        editor.print();          // "Hello, World"

        history.undo(editor);
        editor.print();          // "Hello World"
        history.undo(editor);
        editor.print();          // "Hello"
        history.undo(editor);
        editor.print();          // ""

        if (!history.undo(editor)) System.out.println("Nothing to undo");
    }
}
