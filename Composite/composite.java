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

import java.util.*;

interface FileSystemItem {
    int getSize();
    void print(String indent);
}

// Leaf
class File implements FileSystemItem {
    private final String name;
    private final int size;

    public File(String name, int size) {
        this.name = name;
        this.size = size;
    }

    @Override
    public int getSize() {
        return size;
    }

    @Override
    public void print(String indent) {
        System.out.println(indent + "- " + name + " (" + size + " KB)");
    }
}

// Composite
class Folder implements FileSystemItem {
    private final String name;
    private final List<FileSystemItem> children = new ArrayList<>();

    public Folder(String name) {
        this.name = name;
    }

    public void add(FileSystemItem item) {
        children.add(item);
    }

    @Override
    public int getSize() {
        int total = 0;
        for (FileSystemItem child : children) {
            total += child.getSize(); // works the same for File and Folder
        }
        return total;
    }

    @Override
    public void print(String indent) {
        System.out.println(indent + "+ " + name + "/ (" + getSize() + " KB)");
        for (FileSystemItem child : children) {
            child.print(indent + "    ");
        }
    }
}

class Main {
    public static void main(String[] args) {
        Folder root = new Folder("root");
        root.add(new File("resume.pdf", 120));

        Folder photos = new Folder("photos");
        photos.add(new File("goa.jpg", 2048));
        photos.add(new File("manali.jpg", 3072));

        Folder code = new Folder("code");
        code.add(new File("Main.java", 4));

        Folder lld = new Folder("lld");
        lld.add(new File("ParkingLot.java", 8));
        code.add(lld); // folder inside folder

        root.add(photos);
        root.add(code);

        root.print("");
        System.out.println("Total size: " + root.getSize() + " KB"); // 5252
    }
}
