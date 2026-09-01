#include <iostream>
using namespace std;

class InvoiceRepository {
public:
    virtual void saveInvoice() = 0;
    virtual ~InvoiceRepository() = default;
};

class DatabaseInvoiceRepository : public InvoiceRepository {
public:
    void saveInvoice() override {
        cout << "Invoice saved to database\n";
    }
};

class InvoiceService {
public:
    void calculateTotal() {
        cout << "Invoice total calculated\n";
    }
};

class InvoicePrinter {
public:
    void printInvoice() {
        cout << "Invoice printed\n";
    }
};

int main() {

    InvoiceService service;
    service.calculateTotal();

    InvoicePrinter printer;
    printer.printInvoice();

    DatabaseInvoiceRepository repo;
    repo.saveInvoice();
}
