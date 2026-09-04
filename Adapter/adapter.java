import java.util.*;
import java.lang.*;
import java.io.*;

interface PaymentGateway{
    void pay(String orderId, double amount);
}

class PayUGateway implements PaymentGateway{
    @Override
    public void pay(String orderId, double amount){
        System.out.println("Paid: INR " + amount + " using PayU for order: " + orderId);
    }
}

class RazorpayAPI{
    public void makePayment(String invoiceId, double amountInRupees){
        System.out.println("Paid: INR " + amountInRupees + " using Razorpay for invoice: " + invoiceId);
    }
}


//Adapter class
class RazorpayAdapter implements PaymentGateway{
    private RazorpayAPI razorpayAPI;
    
    public RazorpayAdapter(RazorpayAPI razorpayAPI){
        this.razorpayAPI = razorpayAPI;
    }
    
    @Override
    public void pay(String orderId, double amount){
        razorpayAPI.makePayment(orderId, amount); 
    }
}

class CheckoutService{
    private PaymentGateway paymentGateway;
    
    public CheckoutService(PaymentGateway paymentGateway){
        this.paymentGateway = paymentGateway;
    }
    public void checkout(String orderId, double amount){
        paymentGateway.pay(orderId, amount);
    }
}

class Main
{
	public static void main (String[] args) throws java.lang.Exception
	{
        CheckoutService checkoutService = new CheckoutService(new RazorpayAdapter(new RazorpayAPI()));
        checkoutService.checkout("123", 1000);
	}
}
