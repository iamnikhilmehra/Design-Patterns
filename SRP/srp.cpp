#include <iostream>
using namespace std;

// Each class has exactly one reason to change:
// pricing rules -> InvoiceService, print layout -> InvoicePrinter, storage -> InvoiceRepository

class InvoiceRepository {
public:
    virtual void saveInvoice(double total) = 0;
    virtual ~InvoiceRepository() = default;
};

class DatabaseInvoiceRepository : public InvoiceRepository {
public:
    void saveInvoice(double total) override {
        cout << "Invoice of Rs " << total << " saved to database\n";
    }
};

class InvoiceService {
public:
    double calculateTotal(double price, int quantity) {
        return price * quantity;
    }
};

class InvoicePrinter {
public:
    void printInvoice(double total) {
        cout << "========== INVOICE ==========\n";
        cout << "Total Amount: Rs " << total << "\n";
        cout << "=============================\n";
    }
};

int main() {

    InvoiceService invoiceService;
    InvoicePrinter invoicePrinter;
    DatabaseInvoiceRepository invoiceRepository;

    double total = invoiceService.calculateTotal(500, 2);

    invoicePrinter.printInvoice(total);

    invoiceRepository.saveInvoice(total);

    return 0;
}
