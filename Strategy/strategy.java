/*
Strategy (Behavioral)

Defines a family of algorithms, puts each in its own class, and lets the
client swap them at runtime. The context class doesn't care which one it holds.

Use when: several ways to do the same job: fare calculation, route finding,
payment methods, sorting, rate limiting (token bucket vs sliding window).
Replaces long if-else / switch chains on "type".
Real Java example: Collections.sort(list, comparator), the Comparator is the strategy.

Note: DIP/dip.java (RecommendationStrategy) also uses this pattern. DIP is the
principle ("depend on abstractions"), Strategy is one common way to apply it.

   RideFareCalculator ---has-a---> FareStrategy
                                   /     |      \
                        NormalFare  SurgeFare  PoolFare
*/

interface FareStrategy {
    double calculateFare(double distanceKm, double minutes);
    String name();
}

class NormalFare implements FareStrategy {
    @Override
    public double calculateFare(double distanceKm, double minutes) {
        return 50 + distanceKm * 12 + minutes * 1;
    }

    @Override
    public String name() { return "Normal"; }
}

class SurgeFare implements FareStrategy {
    private final double multiplier;

    public SurgeFare(double multiplier) {
        this.multiplier = multiplier;
    }

    @Override
    public double calculateFare(double distanceKm, double minutes) {
        return (50 + distanceKm * 12 + minutes * 1) * multiplier;
    }

    @Override
    public String name() { return "Surge x" + multiplier; }
}

class PoolFare implements FareStrategy {
    @Override
    public double calculateFare(double distanceKm, double minutes) {
        return (50 + distanceKm * 12 + minutes * 1) * 0.6; // 40% cheaper for sharing
    }

    @Override
    public String name() { return "Pool"; }
}

// Context
class RideFareCalculator {
    private FareStrategy strategy;

    public RideFareCalculator(FareStrategy strategy) {
        this.strategy = strategy;
    }

    public void setStrategy(FareStrategy strategy) { // swap at runtime
        this.strategy = strategy;
    }

    public void printFare(double distanceKm, double minutes) {
        System.out.println(strategy.name() + " fare: Rs " + strategy.calculateFare(distanceKm, minutes));
    }
}

class Main {
    public static void main(String[] args) {
        RideFareCalculator calculator = new RideFareCalculator(new NormalFare());
        calculator.printFare(10, 20);   // 190.0

        calculator.setStrategy(new SurgeFare(1.5));
        calculator.printFare(10, 20);   // 285.0

        calculator.setStrategy(new PoolFare());
        calculator.printFare(10, 20);   // 114.0

        // new pricing rule (e.g. NightFare) = new class, RideFareCalculator untouched (OCP)
    }
}
