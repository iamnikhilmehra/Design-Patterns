/*
Flyweight (Structural)

Saves memory when you have a huge number of similar objects, by sharing
the common part instead of copying it into every object.

- Intrinsic state: same for many objects, read-only, SHARED (car model, icon, color)
- Extrinsic state: different per object, kept outside or passed in (x, y position)

Example: a ride-hailing map shows 1,00,000 cars. Each car has a position (extrinsic),
but there are only a few car types, each with a heavy icon (intrinsic).
Without flyweight: 1,00,000 icons in memory. With flyweight: one per car type.

Other uses: characters in a text editor, trees/bullets in games, String pool in Java.
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

// Flyweight: intrinsic, shared, immutable
class CarType {
private:
    string name;
    string color;
    string icon; // imagine a large image here

public:
    CarType(string name, string color, string icon) {
        this->name = name;
        this->color = color;
        this->icon = icon;
    }

    void draw(int x, int y) const {
        cout << "Drawing " << color << " " << name << " " << icon << " at (" << x << ", " << y << ")" << endl;
    }
};

// Flyweight factory: hands out a shared CarType instead of creating a new one
class CarTypeFactory {
private:
    unordered_map<string, CarType*> carTypes;

public:
    CarTypeFactory() = default;

    // owns raw pointers: copying would delete them twice, so disable copies
    CarTypeFactory(const CarTypeFactory&) = delete;
    CarTypeFactory& operator=(const CarTypeFactory&) = delete;

    CarType* getCarType(string name, string color, string icon) {
        string key = name + "_" + color;
        if (carTypes.find(key) == carTypes.end()) {
            cout << "  (creating new CarType: " << key << ")" << endl;
            carTypes[key] = new CarType(name, color, icon);
        }
        return carTypes[key];
    }

    int count() {
        return carTypes.size();
    }

    ~CarTypeFactory() {
        for (auto& entry : carTypes) {
            delete entry.second;
        }
    }
};

// Context: extrinsic state + pointer to the shared flyweight
class Car {
private:
    int x, y;
    const CarType* type;

public:
    Car(int x, int y, const CarType* type) {
        this->x = x;
        this->y = y;
        this->type = type;
    }

    void draw() const {
        type->draw(x, y);
    }
};

int main() {
    CarTypeFactory factory;
    vector<Car> cars;

    for (int i = 0; i < 6; i++) {
        if (i % 3 == 0) cars.push_back(Car(i * 10, i * 5, factory.getCarType("Sedan", "White", "[sedan.png]")));
        if (i % 3 == 1) cars.push_back(Car(i * 10, i * 5, factory.getCarType("Hatchback", "Red", "[hatch.png]")));
        if (i % 3 == 2) cars.push_back(Car(i * 10, i * 5, factory.getCarType("Auto", "Yellow", "[auto.png]")));
    }

    for (const Car& car : cars) {
        car.draw();
    }

    cout << "Cars on map: " << cars.size() << ", CarType objects in memory: " << factory.count() << endl; // 6 vs 3
    return 0;
}
