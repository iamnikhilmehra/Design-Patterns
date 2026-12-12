/*
Decorator (Structural)

Adds behaviour to an object at runtime by wrapping it in another object
with the same interface. Wrappers can be stacked in any order.

Use when: add-ons that combine freely (pizza toppings, coffee extras),
or cross-cutting features (logging, compression, encryption on a stream).
Real Java example: new BufferedReader(new InputStreamReader(System.in))

        Pizza (interface)
        /             \
  Margherita       ToppingDecorator  ---has-a---> Pizza
                    /          \
             ExtraCheese     Olives
*/

interface Pizza {
    String getDescription();
    double getCost();
}

class Margherita implements Pizza {
    @Override
    public String getDescription() { return "Margherita"; }

    @Override
    public double getCost() { return 200; }
}

class FarmHouse implements Pizza {
    @Override
    public String getDescription() { return "FarmHouse"; }

    @Override
    public double getCost() { return 300; }
}

// Base decorator: IS-A Pizza and HAS-A Pizza
abstract class ToppingDecorator implements Pizza {
    protected final Pizza pizza;

    public ToppingDecorator(Pizza pizza) {
        this.pizza = pizza;
    }
}

class ExtraCheese extends ToppingDecorator {
    public ExtraCheese(Pizza pizza) { super(pizza); }

    @Override
    public String getDescription() { return pizza.getDescription() + " + Extra Cheese"; }

    @Override
    public double getCost() { return pizza.getCost() + 50; }
}

class Olives extends ToppingDecorator {
    public Olives(Pizza pizza) { super(pizza); }

    @Override
    public String getDescription() { return pizza.getDescription() + " + Olives"; }

    @Override
    public double getCost() { return pizza.getCost() + 30; }
}

class Main {
    public static void main(String[] args) {
        Pizza pizza1 = new Margherita();
        System.out.println(pizza1.getDescription() + " = Rs " + pizza1.getCost());

        Pizza pizza2 = new Olives(new ExtraCheese(new Margherita()));
        System.out.println(pizza2.getDescription() + " = Rs " + pizza2.getCost());

        Pizza pizza3 = new ExtraCheese(new ExtraCheese(new FarmHouse()));
        System.out.println(pizza3.getDescription() + " = Rs " + pizza3.getCost());

        /*
        Output:
        Margherita = Rs 200.0
        Margherita + Extra Cheese + Olives = Rs 280.0
        FarmHouse + Extra Cheese + Extra Cheese = Rs 400.0
        */
    }
}
