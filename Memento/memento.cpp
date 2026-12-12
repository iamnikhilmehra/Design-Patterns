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

#include <iostream>
#include <string>
#include <stack>
using namespace std;

class TextEditor;

// Memento: fields are private, only TextEditor (friend) can read them
class EditorMemento {
private:
    string content;
    int cursor;

    EditorMemento(string content, int cursor) {
        this->content = content;
        this->cursor = cursor;
    }

    friend class TextEditor;
};

// Originator
class TextEditor {
private:
    string content;
    int cursor = 0;

public:
    void type(string text) {
        content.insert(cursor, text);
        cursor += text.size();
    }

    void moveCursor(int position) {
        if (position >= 0 && position <= (int)content.size()) cursor = position;
    }

    EditorMemento save() {
        return EditorMemento(content, cursor);
    }

    void restore(const EditorMemento& memento) {
        content = memento.content;
        cursor = memento.cursor;
    }

    void print() {
        cout << "\"" << content << "\" (cursor at " << cursor << ")" << endl;
    }
};

// Caretaker
class History {
private:
    stack<EditorMemento> snapshots;

public:
    void push(const EditorMemento& memento) { snapshots.push(memento); }

    bool undo(TextEditor& editor) {
        if (snapshots.empty()) return false;
        editor.restore(snapshots.top());
        snapshots.pop();
        return true;
    }
};

int main() {
    TextEditor editor;
    History history;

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

    if (!history.undo(editor)) cout << "Nothing to undo" << endl;

    return 0;
}
