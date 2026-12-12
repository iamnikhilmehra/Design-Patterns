/*
Flyweight (Structural)

Saves memory when you have a huge number of similar objects, by sharing
the common part instead of copying it into every object.

- Intrinsic state: same for many objects, read-only, SHARED (car model, icon, color)
- Extrinsic state: different per object, kept outside or passed in (x, y position)

Example: a ride-hailing map shows 1,00,000 cars. Each car has a position (extrinsic),
but there are only a few car types, each with a heavy icon (intrinsic).
Without flyweight: 1,00,000 icons in memory. With flyweight: one per car type.

Other uses: characters in a text editor, trees/bullets in games,
Java String pool, Integer.valueOf() caching -128..127.
*/

import java.util.*;

// Flyweight: intrinsic, shared, immutable
final class CarType {
    private final String name;
    private final String color;
    private final String icon; // imagine a large image here

    public CarType(String name, String color, String icon) {
        this.name = name;
        this.color = color;
        this.icon = icon;
    }

    public void draw(int x, int y) {
        System.out.println("Drawing " + color + " " + name + " " + icon + " at (" + x + ", " + y + ")");
    }
}

// Flyweight factory: hands out a shared CarType instead of creating a new one
class CarTypeFactory {
    private final Map<String, CarType> carTypes = new HashMap<>();

    public CarType getCarType(String name, String color, String icon) {
        String key = name + "_" + color;
        return carTypes.computeIfAbsent(key, k -> {
            System.out.println("  (creating new CarType: " + k + ")");
            return new CarType(name, color, icon);
        });
    }

    public int count() {
        return carTypes.size();
    }
}

// Context: extrinsic state + reference to the shared flyweight
class Car {
    private final int x, y;
    private final CarType type;

    public Car(int x, int y, CarType type) {
        this.x = x;
        this.y = y;
        this.type = type;
    }

    public void draw() {
        type.draw(x, y);
    }
}

class Main {
    public static void main(String[] args) {
        CarTypeFactory factory = new CarTypeFactory();
        List<Car> cars = new ArrayList<>();

        for (int i = 0; i < 6; i++) {
            if (i % 3 == 0) cars.add(new Car(i * 10, i * 5, factory.getCarType("Sedan", "White", "[sedan.png]")));
            if (i % 3 == 1) cars.add(new Car(i * 10, i * 5, factory.getCarType("Hatchback", "Red", "[hatch.png]")));
            if (i % 3 == 2) cars.add(new Car(i * 10, i * 5, factory.getCarType("Auto", "Yellow", "[auto.png]")));
        }

        for (Car car : cars) {
            car.draw();
        }

        System.out.println("Cars on map: " + cars.size() + ", CarType objects in memory: " + factory.count()); // 6 vs 3
    }
}
