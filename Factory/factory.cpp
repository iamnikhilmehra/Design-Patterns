#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

class Logistics {
public:
    virtual void send() = 0;

    virtual ~Logistics() = default;
};

class Air : public Logistics {
public:
    void send() override {
        cout << "Send via Air\n";
    }
};

class Road : public Logistics {
public:
    void send() override {
        cout << "Send via Road\n";
    }
};

class Train : public Logistics {
public:
    void send() override {
        cout << "Send via Train\n";
    }
};

class LogisticsFactory {
public:

    static Logistics* getLogistics(string mode) {

        if (mode == "Air") {
            return new Air();
        }
        else if (mode == "Road") {
            return new Road();
        }
        else if (mode == "Train") {
            return new Train();
        }

        // don't silently fall back to a default: a typo like "Trian" would ship by the wrong mode
        throw invalid_argument("Unknown logistics mode: " + mode);
    }
};

class LogisticsService {
public:

    void send(string mode) {

        Logistics* logistics =
            LogisticsFactory::getLogistics(mode);

        logistics->send();

        delete logistics;
    }
};

int main() {

    LogisticsService* logisticsService =
        new LogisticsService();

    logisticsService->send("Train");

    delete logisticsService;

    return 0;
}
