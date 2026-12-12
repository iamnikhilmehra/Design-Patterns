# Design-Patterns
SOLID principles and all 23 GoF design patterns, each in C++ and Java.

Every file is a single runnable program:

```bash
g++ -std=c++17 Observer/observer.cpp -o observer && ./observer
javac -d out Observer/observer.java && java -cp out Main
```

## SOLID Principles

| Principle | Folder | Example |
| --------- | ------ | ------- |
| Single Responsibility | [SRP](SRP) | Invoice calculation, printing and saving split into separate classes |
| Open/Closed | [OCP](OCP) | Add a country's tax without touching `InvoiceService` |
| Liskov Substitution | [LSP](LSP) | Notifications that substitute cleanly (plus a violating example) |
| Interface Segregation | [ISP](ISP) | Separate Rider and Driver interfaces |
| Dependency Inversion | [DIP](DIP) | Recommendation algorithm depends on an abstraction |

## Creational Patterns

| Pattern | Folder | Example |
| ------- | ------ | ------- |
| Singleton | [Singleton](Singleton) | Eager, lazy, thread-safe and Meyers singleton |
| Factory | [Factory](Factory) | Logistics factory (Air / Road / Train) |
| Abstract Factory | [AbstractFactory](AbstractFactory) | Region factory: payment gateway and invoice per country |
| Builder | [Builder](Builder) | Burger meal with optional add-ons |
| Prototype | [Prototype](Prototype) | Email template registry that clones templates |

## Structural Patterns

| Pattern | Folder | Example |
| ------- | ------ | ------- |
| Adapter | [Adapter](Adapter) | Third-party Razorpay API behind our `PaymentGateway` |
| Bridge | [Bridge](Bridge) | Notification type (OTP, Promo) x channel (SMS, Email) |
| Composite | [Composite](Composite) | File system: files and nested folders |
| Decorator | [Decorator](Decorator) | Pizza with stackable toppings |
| Facade | [Facade](Facade) | One `placeOrder()` over inventory, payment, invoice and notification |
| Flyweight | [Flyweight](Flyweight) | Thousands of cars on a map sharing a few car types |
| Proxy | [Proxy](Proxy) | Lazy, access-controlled, caching video service |

## Behavioral Patterns

| Pattern | Folder | Example |
| ------- | ------ | ------- |
| Chain of Responsibility | [ChainOfResponsibility](ChainOfResponsibility) | ATM dispensing 2000 / 500 / 100 notes |
| Command | [Command](Command) | Smart-home remote with undo |
| Interpreter | [Interpreter](Interpreter) | Evaluate `x + 5 * y` from an expression tree |
| Iterator | [Iterator](Iterator) | Playlist with in-order and shuffle iterators |
| Mediator | [Mediator](Mediator) | Chat room with broadcast and private messages |
| Memento | [Memento](Memento) | Text editor undo using snapshots |
| Observer | [Observer](Observer) | "Notify me when back in stock" |
| State | [State](State) | Vending machine: Idle, HasCoin, SoldOut |
| Strategy | [Strategy](Strategy) | Ride fare: normal, surge, pool |
| Template Method | [TemplateMethod](TemplateMethod) | ETL pipeline: CSV and API sources |
| Visitor | [Visitor](Visitor) | Cart GST and shipping without changing item classes |

## Commonly confused patterns

| Pair | Difference |
| ---- | ---------- |
| Factory vs Abstract Factory | Factory creates one product; Abstract Factory creates a family of related products |
| Adapter vs Facade | Adapter converts one interface; Facade simplifies many |
| Decorator vs Proxy | Decorator adds behaviour; Proxy controls access to the real object |
| Strategy vs State | Client picks the strategy; states switch themselves |
| Strategy vs Template Method | Composition, swap the whole algorithm; inheritance, override some steps |
| Bridge vs Strategy | Bridge splits two hierarchies that both grow; Strategy swaps one algorithm |
| Observer vs Mediator | Observer broadcasts one-to-many; Mediator coordinates many-to-many |
| Command vs Memento (undo) | Command runs the inverse action; Memento restores a saved snapshot |

## C++ operators reminder

| Operator | Used with             | Example                            |
| -------- | --------------------- | ---------------------------------- |
| `.`      | Object                | `service.send()`                   |
| `->`     | Pointer to object     | `service->send()`                  |
| `::`     | Class/namespace scope | `LogisticsFactory::getLogistics()` |

```cpp
// Object -> .
LogisticsService service;
service.send("Train");

// Pointer -> ->
LogisticsService* service = new LogisticsService();
service->send("Train");
delete service;

// static class function -> ::
LogisticsFactory::getLogistics("Train");
```
