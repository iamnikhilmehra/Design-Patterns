import java.util.*;
import java.lang.*;
import java.io.*;

/*
DIP - C++ and Java code

class RecommendationStrategy{
    public:
        virtual void recommend() = 0;    
        virtual ~RecommendationStrategy() = default;
};

class TrendingRecommendation: public RecommendationStrategy{
    public:
    void recommend() override{
        
    }
};

class RecentRecommendation: public RecommendationStrategy{
    public:
    void recommend() override{
        
    }
};

class RecommendationAlgorithm{
    private:
        RecommendationStrategy* recommendationStrategy;
        
    public:
        RecommendationAlgorithm(RecommendationStrategy* recommendationStrategy){
            this -> recommendationStrategy = recommendationStrategy;
        }
        
        void recommend(){
            recommendationStrategy -> recommend();
        }
}

int main(){
    RecommendationAlgorithm algo(new TrendingRecommendation());
    algo.recommend();
}

interface RecommendationStrategy{
    void recommend();
};

class TrendingRecommendation implements RecommendationStrategy{
    @Override
    public void recommend(){
        
    }
};

class RecentRecommendation implements RecommendationStrategy{
    @Override
    public void recommend(){
            
    }
};

class RecommendationAlgorithm{
    private RecommendationStrategy recommendationStrategy;
    
    public RecommendationAlgorithm(RecommendationStrategy recommendationStrategy){
        this.recommendationStrategy = recommendationStrategy;
    }
    
    public void recommend(){
        recommendationStrategy.recommend();
    }
};

public class Main{
    public static void main(String[] args){
        RecommendationAlgorithm recommendationAlgorithm = new RecommendationAlgorithm(new TrendingRecommendation());
        recommendationAlgorithm.recommend();
    }
}

*/


/*
ISP in C++ and Java Code

class RiderInterface{
    public:
        virtual void bookRide() = 0;
        virtual void payRide() = 0;
        
        virtual ~RiderInterface() = default;
};

class DriverInterface{
    public:
    virtual void acceptRide() = 0;
    virtual void drive() = 0;
    virtual void endRide() = 0;
    
    virtual ~DriverInterface() = default;
};

class Rider: public RiderInterface{
    public:
    
    void bookRide() override{
        cout << "Book Ride\n";
    }
    void payRide() override{
        cout << "Pay for ride\n";
    }
    
};
class Driver: public DriverInterface{
    public:
    void acceptRide() override{
        cout << "Accept the ride\n";
    }
    
    void drive() override{
         cout << "Driver the car or bike\n";
    }
    
    void endRide() override{
        cout << "End the ride\n";
    }
};



interface RiderInterface{
    void bookRide();
    void payRide();
}

interface DriverInterface{
    void acceptRide();
    void drive();
    void endRide();
}

class Rider implements RiderInterface{
    @Override
    public void bookRide(){
        System.out.println("Book Ride");
    }
    
    @Override
    public void payRide(){
        System.out.println("Pay for ride");
    }
}

class Driver implements DriverInterface{
    @Override
    public void acceptRide(){
        System.out.println("Accept the ride");
    }
    
    @Override
    public void drive(){
        System.out.println("Driver the car or bike");
    }
    
    @Override
    public void endRide(){
        System.out.println("End the ride");
    }
}

*/




/*
// LSP for Notification in c++ and java


class Notification{
  public:
    virtual void send(){
        cout << "Notification Send\n";
    }
    virtual ~Notification() = default;
};

class TextNotification : public Notification{
    public:
        void send() override{
            cout << "TextNotification Sent\n";
        }
};

class WhatsappNotification : public Notification{
    public:
        void send() override{
            cout << "WhatsappNotification sent\n";
        }
};

int main(){
    Notification *notification = new TextNotification();
    notification -> send();
    
    delete notification;
}


class Notification{
    public void send(){
        System.out.println("Notification Send");
    }
}


class TextNotification extends Notification{
    @override
    public void send(){
        System.out.println("Text sent");
    }
}

class WhatsappNotification extends Notification{
    @override
    public void send(){
        System.out.println("WhatsappNotification sent");
    }
}


class Codechef
{
	public static void main (String[] args) throws java.lang.Exception
	{
// 		Notification notification = new Notification();
// 		notification.send();
        notification notification = new TextNotification();
        notification.send();
        
	}
}

*/


/
*
//Java and C++ OCP implementation

// interface TaxCalculator{
//     double amountAfterTax(double amount);
// }

// class IndianTax implements TaxCalculator{
//     public double amountAfterTax(double amount){
//         return (0.18 + amount) * amount;
//     }
// }

// class InvoiceService{
//     public void calculate(){
//         TaxCalculator taxCalculator = new IndianTax();
//         taxCalculator.amountAfterTax(100);
//     }
// }


// class TaxCalculator{
//     public:
//         virtual double amountAfterTax(double amount) = 0;
//         virtual ~TaxCalculator() = default;
// };

// class IndianTax:public TaxCalculator{
//     public:
//         double amountAfterTax(double amount) override{
//             return (0.18 + amount) * amount;
//         }
// };

// class InvoiceService{
//     public:
//         void calculate(){
//             TaxCalculator* taxCalculator = new IndianTax();
//             taxCalculator -> amountAfterTax(100);
            
//             delete taxCalculator;
//         }
// };


*
/



/*

SRP - C++ and Java

interface InvoiceRepository {
    void saveInvoice();
}

class DatabaseInvoiceRepository implements InvoiceRepository {
    @Override
    public void saveInvoice() {
        System.out.println("Invoice saved to database");
    }
}

class InvoiceService {
    public void calculateTotal() {
        System.out.println("Invoice total calculated");
    }
}

class InvoicePrinter {
    public void printInvoice() {
        System.out.println("Invoice printed");
    }
} 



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
 
*/
