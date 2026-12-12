/*
              RegionFactory
              /           \
             /             \
    IndiaFactory          USFactory
       /    \               /    \
      /      \             /      \
 Razorpay   PayU       Stripe    Paypal
     |        |            |        |
     +--------+------------+--------+
              |
       PaymentGateway
                  

IndiaFactory -> GSTInvoice
USFactory    -> USInvoice
*/

    
#include<bits/stdc++.h>
using namespace std;

//abstract class for PaymentGateway
class PaymentGateway{
    public:
    virtual void processPayment(double amount) = 0;
    virtual ~PaymentGateway() = default;
};

class RazorpayGateway: public PaymentGateway{
    public:
        void processPayment(double amount) override{
            cout << "Process Payment via RazorpayGateway in INR: " << amount << endl;
        }
};
class PayUGateway: public PaymentGateway{
    public:
        void processPayment(double amount) override{
            cout << "Process Payment via PayUGateway in INR: " << amount << endl;
        }
};

class StripeGateway: public PaymentGateway{
    public:
        void processPayment(double amount) override{
            cout << "Process Payment via StripeGateway in USD: " << amount << endl;
        }
};

class PaypalGateway: public PaymentGateway{
    public:
        void processPayment(double amount) override{
            cout << "Process Payment via PaypalGateway in USD: " << amount << endl;
        }
};

//abstract class for invoice
class Invoice{
    public:
        virtual void generateInvoice() = 0;
        virtual ~Invoice() = default;
};

class GSTInvoice: public Invoice{
    public:
        void generateInvoice() override{
            cout << "Generating Invoice in GST Format\n";
        }
};

class USInvoice: public Invoice{
    public:
        void generateInvoice() override{
            cout << "Generating Invoice in US Format\n";
        }
};

//abstract class for RegionFactory
class RegionFactory{
    public:
        virtual PaymentGateway* createPaymentGateway(string gatewayType) = 0;
        virtual Invoice* createInvoice() = 0;
        virtual ~RegionFactory() = default;
};

class IndiaFactory: public RegionFactory{
  public:
        PaymentGateway* createPaymentGateway(string gatewayType) override{
            if(gatewayType == "razorpay")
                    return new RazorpayGateway();
            else if(gatewayType == "payu")
                    return new PayUGateway();
            else
                throw invalid_argument("Unsupported Payment Gateway Type");
        }
        Invoice* createInvoice() override{
            return new GSTInvoice();
        }
};

class USFactory: public RegionFactory{
  public:
        PaymentGateway* createPaymentGateway(string gatewayType) override{
                if(gatewayType == "stripe")
                    return new StripeGateway();
                else if(gatewayType == "paypal")
                    return new PaypalGateway();
                else
                    throw invalid_argument("Unsupported Payment Gateway Type");
        }
        Invoice* createInvoice() override{
            return new USInvoice();
        }
};

class CheckoutService{
  private:
        PaymentGateway* paymentGateway;
        Invoice* invoice;
    
  public:
        CheckoutService(RegionFactory* factory, string gatewayType){
            this -> paymentGateway = factory -> createPaymentGateway(gatewayType);
            this -> invoice = factory -> createInvoice();
        }

        // owns raw pointers, so copying would double-delete them (rule of three)
        CheckoutService(const CheckoutService&) = delete;
        CheckoutService& operator=(const CheckoutService&) = delete;
        void completeOrder(double amount){
            paymentGateway -> processPayment(amount);
            invoice -> generateInvoice();
        }
        
        ~CheckoutService(){
            delete paymentGateway;
            delete invoice;
        }
};

int main() {

    IndiaFactory indiaFactory;

    CheckoutService checkoutServiceIndia(
        &indiaFactory,
        "razorpay"
    );

    checkoutServiceIndia.completeOrder(10000);


    USFactory usFactory;

    CheckoutService checkoutServiceUSA(
        &usFactory,
        "stripe"
    );

    checkoutServiceUSA.completeOrder(14000);


    return 0;
}
