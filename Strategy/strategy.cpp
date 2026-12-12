/*
Strategy (Behavioral)

Defines a family of algorithms, puts each in its own class, and lets the
client swap them at runtime. The context class doesn't care which one it holds.

Use when: several ways to do the same job: fare calculation, route finding,
payment methods, sorting, rate limiting (token bucket vs sliding window).
Replaces long if-else / switch chains on "type".

Note: DIP/dip.cpp (RecommendationStrategy) also uses this pattern. DIP is the
principle ("depend on abstractions"), Strategy is one common way to apply it.

   RideFareCalculator ---has-a---> FareStrategy
                                   /     |      \
                        NormalFare  SurgeFare  PoolFare
*/

#include <iostream>
#include <string>
using namespace std;

class FareStrategy {
public:
    virtual double calculateFare(double distanceKm, double minutes) = 0;
    virtual string name() = 0;
    virtual ~FareStrategy() = default;
};

class NormalFare : public FareStrategy {
public:
    double calculateFare(double distanceKm, double minutes) override {
        return 50 + distanceKm * 12 + minutes * 1;
    }
    string name() override { return "Normal"; }
};

class SurgeFare : public FareStrategy {
private:
    double multiplier;

public:
    SurgeFare(double multiplier) {
        this->multiplier = multiplier;
    }

    double calculateFare(double distanceKm, double minutes) override {
        return (50 + distanceKm * 12 + minutes * 1) * multiplier;
    }
    string name() override { return "Surge x" + to_string(multiplier).substr(0, 3); }
};

class PoolFare : public FareStrategy {
public:
    double calculateFare(double distanceKm, double minutes) override {
        return (50 + distanceKm * 12 + minutes * 1) * 0.6; // 40% cheaper for sharing
    }
    string name() override { return "Pool"; }
};

// Context
class RideFareCalculator {
private:
    FareStrategy* strategy;

public:
    RideFareCalculator(FareStrategy* strategy) {
        this->strategy = strategy;
    }

    void setStrategy(FareStrategy* strategy) { // swap at runtime
        this->strategy = strategy;
    }

    void printFare(double distanceKm, double minutes) {
        cout << strategy->name() << " fare: Rs " << strategy->calculateFare(distanceKm, minutes) << endl;
    }
};

int main() {
    NormalFare normal;
    SurgeFare surge(1.5);
    PoolFare pool;

    RideFareCalculator calculator(&normal);
    calculator.printFare(10, 20);   // 50 + 120 + 20 = 190

    calculator.setStrategy(&surge);
    calculator.printFare(10, 20);   // 285

    calculator.setStrategy(&pool);
    calculator.printFare(10, 20);   // 114

    // new pricing rule (e.g. NightFare) = new class, RideFareCalculator untouched (OCP)
    return 0;
}
