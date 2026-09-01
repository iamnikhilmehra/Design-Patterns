interface TaxCalculator {
    double amountAfterTax(double amount);
}

// Indian Tax (18%)
class IndianTax implements TaxCalculator {
    @Override
    public double amountAfterTax(double amount) {
        return amount + (amount * 0.18);
    }
}

// USA Tax (10%)
class USATax implements TaxCalculator {
    @Override
    public double amountAfterTax(double amount) {
        return amount + (amount * 0.10);
    }
}

// Service class
class InvoiceService {

    public void calculate(TaxCalculator taxCalculator, double amount) {
        double total = taxCalculator.amountAfterTax(amount);
        System.out.println("Amount after tax: ₹" + total);
    }
}

public class Main {

    public static void main(String[] args) {

        InvoiceService invoiceService = new InvoiceService();

        invoiceService.calculate(new IndianTax(), 1000);

        invoiceService.calculate(new USATax(), 1000);
    }
}
