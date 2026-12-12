/*
Composite (Structural)

Treat single objects (leaf) and groups of objects (composite) the same way,
through one interface. Builds tree structures.

Use when: data is a part-whole hierarchy: file system (File / Folder),
org chart (Employee / Manager), UI (Button / Panel), menu (Item / SubMenu).

The client calls getSize() on a folder and doesn't care whether it holds
files or more folders; the call recurses down the tree.

       FileSystemItem
        /          \
     File         Folder ---has many---> FileSystemItem
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class FileSystemItem {
public:
    virtual int getSize() = 0;
    virtual void print(string indent) = 0;
    virtual ~FileSystemItem() = default;
};

// Leaf
class File : public FileSystemItem {
private:
    string name;
    int size;

public:
    File(string name, int size) {
        this->name = name;
        this->size = size;
    }

    int getSize() override {
        return size;
    }

    void print(string indent) override {
        cout << indent << "- " << name << " (" << size << " KB)" << endl;
    }
};

// Composite
class Folder : public FileSystemItem {
private:
    string name;
    vector<FileSystemItem*> children;

public:
    Folder(string name) {
        this->name = name;
    }

    // owns raw pointers: copying would delete them twice, so disable copies
    Folder(const Folder&) = delete;
    Folder& operator=(const Folder&) = delete;

    void add(FileSystemItem* item) {
        children.push_back(item);
    }

    int getSize() override {
        int total = 0;
        for (FileSystemItem* child : children) {
            total += child->getSize(); // works the same for File and Folder
        }
        return total;
    }

    void print(string indent) override {
        cout << indent << "+ " << name << "/ (" << getSize() << " KB)" << endl;
        for (FileSystemItem* child : children) {
            child->print(indent + "    ");
        }
    }

    // folder owns its children
    ~Folder() override {
        for (FileSystemItem* child : children) {
            delete child;
        }
    }
};

int main() {
    Folder* root = new Folder("root");
    root->add(new File("resume.pdf", 120));

    Folder* photos = new Folder("photos");
    photos->add(new File("goa.jpg", 2048));
    photos->add(new File("manali.jpg", 3072));

    Folder* code = new Folder("code");
    code->add(new File("main.cpp", 4));

    Folder* lld = new Folder("lld");
    lld->add(new File("parkingLot.cpp", 8));
    code->add(lld); // folder inside folder

    root->add(photos);
    root->add(code);

    root->print("");
    cout << "Total size: " << root->getSize() << " KB" << endl; // 5252

    delete root; // deletes the whole tree
    return 0;
}
