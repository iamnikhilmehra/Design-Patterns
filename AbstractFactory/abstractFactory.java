import java.util.*;
import java.lang.*;
import java.io.*;

interface PaymentGateway{
    void processPayment(double amount);
}

class RazorpayGateway implements PaymentGateway{
    @Override
    public void processPayment(double amount){
        System.out.println("Process INR Payment via Razorpay: " + amount);
    }
}
class PayUGateway implements PaymentGateway{
    @Override
    public void processPayment(double amount){
        System.out.println("Process INR Payment via PayU: " + amount);
    }
}

class PaypalGateway implements PaymentGateway{
    @Override
    public void processPayment(double amount){
        System.out.println("Process USD Payment via Paypal: " + amount);
    }
}

class StripeGateway implements PaymentGateway{
    @Override
    public void processPayment(double amount){
        System.out.println("Process USD Payment via Stripe: " + amount);
    }
}


interface Invoice{
    void generateInvoice();
}

class GSTInvoice implements Invoice{
    @Override
    public void generateInvoice(){
        System.out.println("Generating GST Invoice for India.");
    }
}

class USInvoice implements Invoice{
    @Override
    public void generateInvoice(){
        System.out.println("Generating Invoice for USA.");
    }
}

interface RegionFactory{
    PaymentGateway createPaymentGateway(String gatewayType);
    Invoice createInvoice();
}

class IndiaFactory implements RegionFactory{
    @Override
    public PaymentGateway createPaymentGateway(String gatewayType){
        switch(gatewayType.toLowerCase()){
            case "razorpay":
                return new RazorpayGateway();
            case "payu":
                return new PayUGateway();
            default:
                throw new IllegalArgumentException("Unsupported Payment Gateway Type");
        }
    }
    @Override
    public Invoice createInvoice(){
        return new GSTInvoice();
    }
}

class USFactory implements RegionFactory{
    @Override
    public PaymentGateway createPaymentGateway(String gatewayType){
        switch(gatewayType.toLowerCase()){
            case "paypal":
                return new PaypalGateway();
            case "stripe":
                return new StripeGateway();
            default:
                throw new IllegalArgumentException("Unsupported Payment Gateway Type");
        }
    }
    @Override
    public Invoice createInvoice(){
        return new USInvoice();
    }
}

class CheckoutService{
    private PaymentGateway paymentGateway;
    private Invoice invoice;
    
    public CheckoutService(RegionFactory factory, String gatewayType){
        this.paymentGateway = factory.createPaymentGateway(gatewayType);
        this.invoice = factory.createInvoice();
    }
    
    public void completeOrder(double amount){
        paymentGateway.processPayment(amount);
        invoice.generateInvoice();
    }
}

class Main
{
	public static void main (String[] args) throws java.lang.Exception
	{
        CheckoutService checkoutServiceIndia = new CheckoutService(new IndiaFactory(), "razorpay");
        checkoutServiceIndia.completeOrder(1000);
        
        CheckoutService checkoutServiceUSA = new CheckoutService(new USFactory(), "stripe");
        checkoutServiceUSA.completeOrder(14000);
	}
}
