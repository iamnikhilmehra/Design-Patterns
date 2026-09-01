#include <iostream>
using namespace std;

// Abstract class (Abstraction)
class TaxCalculator {
public:
    virtual double amountAfterTax(double amount) = 0;
    virtual ~TaxCalculator() = default;
};

// Concrete implementation for India
class IndianTax : public TaxCalculator {
public:
    double amountAfterTax(double amount) override {
        return amount + (amount * 0.18);   // 18% GST
    }
};

// Another implementation for the USA
class USATax : public TaxCalculator {
public:
    double amountAfterTax(double amount) override {
        return amount + (amount * 0.10);   // 10% tax
    }
};

// Service class
class InvoiceService {
public:
    void calculate(TaxCalculator* taxCalculator, double amount) {
        double total = taxCalculator->amountAfterTax(amount);
        cout << "Amount after tax: ₹" << total << endl;
    }
};

int main() {
    InvoiceService invoiceService;

    TaxCalculator* indianTax = new IndianTax();
    invoiceService.calculate(indianTax, 1000);
    delete indianTax;

    TaxCalculator* usaTax = new USATax();
    invoiceService.calculate(usaTax, 1000);
    delete usaTax;

    return 0;
}
