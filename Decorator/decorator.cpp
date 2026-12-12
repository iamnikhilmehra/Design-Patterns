/*
Decorator (Structural)

Adds behaviour to an object at runtime by wrapping it in another object
with the same interface. Wrappers can be stacked in any order.

Use when: add-ons that combine freely (pizza toppings, coffee extras),
or cross-cutting features (logging, compression, encryption on a stream).

Why not inheritance? Margherita + cheese + olives would need a class
for every combination (class explosion). Decorators need one class per add-on.

        Pizza (interface)
        /             \
  Margherita       ToppingDecorator  ---has-a---> Pizza
                    /          \
             ExtraCheese     Olives
*/

#include <iostream>
#include <string>
using namespace std;

class Pizza {
public:
    virtual string getDescription() = 0;
    virtual double getCost() = 0;
    virtual ~Pizza() = default;
};

class Margherita : public Pizza {
public:
    string getDescription() override { return "Margherita"; }
    double getCost() override { return 200; }
};

class FarmHouse : public Pizza {
public:
    string getDescription() override { return "FarmHouse"; }
    double getCost() override { return 300; }
};

// Base decorator: IS-A Pizza and HAS-A Pizza
class ToppingDecorator : public Pizza {
protected:
    Pizza* pizza;

public:
    ToppingDecorator(Pizza* pizza) {
        this->pizza = pizza;
    }

    // owns raw pointers: copying would delete them twice, so disable copies
    ToppingDecorator(const ToppingDecorator&) = delete;
    ToppingDecorator& operator=(const ToppingDecorator&) = delete;

    // the decorator owns the wrapped pizza, so deleting the outer one frees the whole chain
    ~ToppingDecorator() override {
        delete pizza;
    }
};

class ExtraCheese : public ToppingDecorator {
public:
    ExtraCheese(Pizza* pizza) : ToppingDecorator(pizza) {}

    string getDescription() override { return pizza->getDescription() + " + Extra Cheese"; }
    double getCost() override { return pizza->getCost() + 50; }
};

class Olives : public ToppingDecorator {
public:
    Olives(Pizza* pizza) : ToppingDecorator(pizza) {}

    string getDescription() override { return pizza->getDescription() + " + Olives"; }
    double getCost() override { return pizza->getCost() + 30; }
};

int main() {
    Pizza* pizza1 = new Margherita();
    cout << pizza1->getDescription() << " = Rs " << pizza1->getCost() << endl;

    Pizza* pizza2 = new Olives(new ExtraCheese(new Margherita()));
    cout << pizza2->getDescription() << " = Rs " << pizza2->getCost() << endl;

    Pizza* pizza3 = new ExtraCheese(new ExtraCheese(new FarmHouse())); // same topping twice
    cout << pizza3->getDescription() << " = Rs " << pizza3->getCost() << endl;

    delete pizza1;
    delete pizza2;
    delete pizza3;

    /*
    Output:
    Margherita = Rs 200
    Margherita + Extra Cheese + Olives = Rs 280
    FarmHouse + Extra Cheese + Extra Cheese = Rs 400
    */
    return 0;
}
