/*
Visitor (Behavioral)

Adds new operations to a set of classes WITHOUT changing those classes.
Each operation becomes a Visitor class with one visit() per element type.
Elements just have accept(visitor), which calls visitor.visit(this).

Use when: the class hierarchy is stable but you keep adding operations:
cart items (tax, shipping, discount), AST nodes in a compiler (type check,
code gen, pretty print), file system (size, search, export).

Double dispatch: item->accept(visitor) picks the item type,
then visitor->visit(this) picks the visitor type. Together they choose the
right code for (ItemType, Operation) without any if/else or casts.

Trade-off: adding an OPERATION is easy (new visitor class).
Adding an ELEMENT TYPE is hard (every visitor needs a new visit method).
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Book;
class Electronics;
class Grocery;

class CartVisitor {
public:
    virtual void visit(Book* book) = 0;
    virtual void visit(Electronics* electronics) = 0;
    virtual void visit(Grocery* grocery) = 0;
    virtual ~CartVisitor() = default;
};

class CartItem {
public:
    virtual void accept(CartVisitor* visitor) = 0;
    virtual ~CartItem() = default;
};

class Book : public CartItem {
public:
    double price;
    Book(double price) { this->price = price; }
    void accept(CartVisitor* visitor) override { visitor->visit(this); }
};

class Electronics : public CartItem {
public:
    double price;
    double weightKg;
    Electronics(double price, double weightKg) {
        this->price = price;
        this->weightKg = weightKg;
    }
    void accept(CartVisitor* visitor) override { visitor->visit(this); }
};

class Grocery : public CartItem {
public:
    double price;
    bool perishable;
    Grocery(double price, bool perishable) {
        this->price = price;
        this->perishable = perishable;
    }
    void accept(CartVisitor* visitor) override { visitor->visit(this); }
};

// Operation 1: GST
class GstVisitor : public CartVisitor {
public:
    double totalTax = 0;
    void visit(Book* book) override { totalTax += 0; }                                  // books exempt
    void visit(Electronics* electronics) override { totalTax += electronics->price * 0.18; }
    void visit(Grocery* grocery) override { totalTax += grocery->price * 0.05; }
};

// Operation 2: shipping (added later, no item class changed)
class ShippingVisitor : public CartVisitor {
public:
    double totalShipping = 0;
    void visit(Book* book) override { totalShipping += 40; }
    void visit(Electronics* electronics) override { totalShipping += 50 + electronics->weightKg * 20; }
    void visit(Grocery* grocery) override { totalShipping += grocery->perishable ? 60 : 30; }
};

int main() {
    Book book(500);
    Electronics headphones(2000, 0.5);
    Grocery milk(60, true);

    vector<CartItem*> cart = {&book, &headphones, &milk};

    GstVisitor gst;
    ShippingVisitor shipping;
    for (CartItem* item : cart) {
        item->accept(&gst);
        item->accept(&shipping);
    }

    cout << "GST: Rs " << gst.totalTax << endl;                 // 0 + 360 + 3 = 363
    cout << "Shipping: Rs " << shipping.totalShipping << endl;  // 40 + 60 + 60 = 160

    return 0;
}
