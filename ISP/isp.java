```java
interface RiderInterface {
    void bookRide();
    void payRide();
}

interface DriverInterface {
    void acceptRide();
    void drive();
    void endRide();
}

class Rider implements RiderInterface {

    @Override
    public void bookRide() {
        System.out.println("Book Ride");
    }

    @Override
    public void payRide() {
        System.out.println("Pay for ride");
    }
}

class Driver implements DriverInterface {

    @Override
    public void acceptRide() {
        System.out.println("Accept the ride");
    }

    @Override
    public void drive() {
        System.out.println("Drive the car or bike");
    }

    @Override
    public void endRide() {
        System.out.println("End the ride");
    }
}

public class Main {

    public static void main(String[] args) {

        Rider rider = new Rider();

        rider.bookRide();
        rider.payRide();

        System.out.println();

        Driver driver = new Driver();

        driver.acceptRide();
        driver.drive();
        driver.endRide();
    }
}
```
