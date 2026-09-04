#include<bits/stdc++.h>
using namespace std;

class PaymentGateway{
    public:
        virtual void pay(string orderId, double amount) = 0;
        virtual ~PaymentGateway() = default;
};

class PayUGateway: public PaymentGateway{
    public:
        void pay(string orderId, double amount) override{
            cout << "Paid: INR " << amount << " using PayU for order: " << orderId << endl;
        }
};

class RazorpayAPI{
    public:
        void makePayment(string invoiceId, double amountInRupees){
            cout << "Paid: INR " << amountInRupees << " using Razorpay for invoice: " << invoiceId << endl;
        }
};

class RazorpayAdapter: public PaymentGateway{
    private:
        RazorpayAPI* razorpayAPI;
        
    public:
        RazorpayAdapter(RazorpayAPI* razorpayAPI){
            this -> razorpayAPI = razorpayAPI;
        }
    
        void pay(string orderId, double amount) override{
            razorpayAPI -> makePayment(orderId, amount);
        }       
        
};

class CheckoutService{
    private:
        PaymentGateway* paymentGateway;
        
    public:
        
        CheckoutService(PaymentGateway* paymentGateway){
            this -> paymentGateway = paymentGateway;
        }
        
        void checkout(string orderId, double amount){
            paymentGateway -> pay(orderId, amount);
        }
};



int main(){
    RazorpayAPI razorpayAPI;
    RazorpayAdapter razorpayAdapter(&razorpayAPI);
    
    CheckoutService checkoutService(&razorpayAdapter);
    
    checkoutService.checkout("123", 1000);

    /*
        // using new keyword, you need to manually delete the objects from the heap memory.
        RazorpayAPI* api = new RazorpayAPI();
        
        RazorpayAdapter* adapter = new RazorpayAdapter(api);
        
        CheckoutService* service = new CheckoutService(adapter);
        
        service->checkout("123", 1000);
        
        // Need cleanup
        delete service;
        delete adapter;
        delete api;
    */
    
    return 0;
}
