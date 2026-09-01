interface InvoiceRepository {
    void saveInvoice(double total);
}

class DatabaseInvoiceRepository implements InvoiceRepository {
    @Override
    public void saveInvoice(double total) {
        System.out.println("Invoice of ₹" + total + " saved to database");
    }
}

class InvoiceService {
    public double calculateTotal(double price, int quantity) {
        return price * quantity;
    }
}

class InvoicePrinter {
    public void printInvoice(double total) {
        System.out.println("========== INVOICE ==========");
        System.out.println("Total Amount: ₹" + total);
        System.out.println("=============================");
    }
}

public class Main {
    public static void main(String[] args) {

        InvoiceService invoiceService = new InvoiceService();
        InvoicePrinter invoicePrinter = new InvoicePrinter();
        InvoiceRepository invoiceRepository = new DatabaseInvoiceRepository();

        double total = invoiceService.calculateTotal(500, 2);

        invoicePrinter.printInvoice(total);

        invoiceRepository.saveInvoice(total);
    }
}
