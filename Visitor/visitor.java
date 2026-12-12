/*
Visitor (Behavioral)

Adds new operations to a set of classes WITHOUT changing those classes.
Each operation becomes a Visitor class with one visit() per element type.
Elements just have accept(visitor), which calls visitor.visit(this).

Use when: the class hierarchy is stable but you keep adding operations:
cart items (tax, shipping, discount), AST nodes in a compiler (type check,
code gen, pretty print), file system (size, search, export).

Double dispatch: item.accept(visitor) picks the item type,
then visitor.visit(this) picks the visitor type. Together they choose the
right code for (ItemType, Operation) without any if/else or instanceof.

Trade-off: adding an OPERATION is easy (new visitor class).
Adding an ELEMENT TYPE is hard (every visitor needs a new visit method).
*/

import java.util.*;

interface CartVisitor {
    void visit(Book book);
    void visit(Electronics electronics);
    void visit(Grocery grocery);
}

interface CartItem {
    void accept(CartVisitor visitor);
}

class Book implements CartItem {
    final double price;
    Book(double price) { this.price = price; }

    @Override
    public void accept(CartVisitor visitor) { visitor.visit(this); }
}

class Electronics implements CartItem {
    final double price;
    final double weightKg;
    Electronics(double price, double weightKg) {
        this.price = price;
        this.weightKg = weightKg;
    }

    @Override
    public void accept(CartVisitor visitor) { visitor.visit(this); }
}

class Grocery implements CartItem {
    final double price;
    final boolean perishable;
    Grocery(double price, boolean perishable) {
        this.price = price;
        this.perishable = perishable;
    }

    @Override
    public void accept(CartVisitor visitor) { visitor.visit(this); }
}

// Operation 1: GST
class GstVisitor implements CartVisitor {
    double totalTax = 0;

    @Override
    public void visit(Book book) { totalTax += 0; } // books exempt

    @Override
    public void visit(Electronics electronics) { totalTax += electronics.price * 0.18; }

    @Override
    public void visit(Grocery grocery) { totalTax += grocery.price * 0.05; }
}

// Operation 2: shipping (added later, no item class changed)
class ShippingVisitor implements CartVisitor {
    double totalShipping = 0;

    @Override
    public void visit(Book book) { totalShipping += 40; }

    @Override
    public void visit(Electronics electronics) { totalShipping += 50 + electronics.weightKg * 20; }

    @Override
    public void visit(Grocery grocery) { totalShipping += grocery.perishable ? 60 : 30; }
}

class Main {
    public static void main(String[] args) {
        List<CartItem> cart = List.of(new Book(500), new Electronics(2000, 0.5), new Grocery(60, true));

        GstVisitor gst = new GstVisitor();
        ShippingVisitor shipping = new ShippingVisitor();
        for (CartItem item : cart) {
            item.accept(gst);
            item.accept(shipping);
        }

        System.out.println("GST: Rs " + gst.totalTax);                // 0 + 360 + 3 = 363.0
        System.out.println("Shipping: Rs " + shipping.totalShipping); // 40 + 60 + 60 = 160.0
    }
}
