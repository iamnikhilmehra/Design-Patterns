#include <iostream>
using namespace std;

class RiderInterface {
public:
    virtual void bookRide() = 0;
    virtual void payRide() = 0;

    virtual ~RiderInterface() = default;
};

class DriverInterface {
public:
    virtual void acceptRide() = 0;
    virtual void drive() = 0;
    virtual void endRide() = 0;

    virtual ~DriverInterface() = default;
};

class Rider : public RiderInterface {
public:
    void bookRide() override {
        cout << "Book Ride\n";
    }

    void payRide() override {
        cout << "Pay for ride\n";
    }
};

class Driver : public DriverInterface {
public:
    void acceptRide() override {
        cout << "Accept the ride\n";
    }

    void drive() override {
        cout << "Drive the car or bike\n";
    }

    void endRide() override {
        cout << "End the ride\n";
    }
};

int main() {

    Rider rider;

    rider.bookRide();
    rider.payRide();

    cout << endl;

    Driver driver;

    driver.acceptRide();
    driver.drive();
    driver.endRide();

    return 0;
}
