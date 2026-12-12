/*
State (Behavioral)

An object changes its behaviour when its internal state changes. Each state
is its own class; the context delegates every action to the current state,
and states decide the next state.

Use when: an object has clear states and the same action behaves differently
in each one: vending machine, ATM, order lifecycle, traffic light, elevator.
Replaces `switch(state)` repeated inside every method.

Vending machine:
   Idle --insertCoin--> HasCoin --selectProduct--> (dispense) --> Idle
    ^                      |
    +------refund----------+
   any state --stock becomes 0--> SoldOut

State vs Strategy: same structure. Strategy is picked by the CLIENT and states
don't know each other. In State, the states themselves trigger transitions.
*/

interface State {
    void insertCoin(VendingMachine machine, int amount);
    void selectProduct(VendingMachine machine);
    void refund(VendingMachine machine);
    String name();
}

class IdleState implements State {
    @Override
    public void insertCoin(VendingMachine machine, int amount) {
        machine.addBalance(amount);
        System.out.println("Inserted Rs " + amount);
        machine.setState(machine.getHasCoinState());
    }

    @Override
    public void selectProduct(VendingMachine machine) { System.out.println("Insert coin first"); }

    @Override
    public void refund(VendingMachine machine) { System.out.println("Nothing to refund"); }

    @Override
    public String name() { return "Idle"; }
}

class HasCoinState implements State {
    @Override
    public void insertCoin(VendingMachine machine, int amount) {
        machine.addBalance(amount);
        System.out.println("Inserted Rs " + amount + ", balance Rs " + machine.getBalance());
    }

    @Override
    public void selectProduct(VendingMachine machine) {
        if (machine.getBalance() < machine.getPrice()) {
            System.out.println("Not enough money. Price Rs " + machine.getPrice()
                    + ", balance Rs " + machine.getBalance());
            return;
        }

        int change = machine.getBalance() - machine.getPrice();
        machine.dispense();
        if (change > 0) System.out.println("Returning change Rs " + change);
        machine.resetBalance();

        machine.setState(machine.getStock() > 0 ? machine.getIdleState() : machine.getSoldOutState());
    }

    @Override
    public void refund(VendingMachine machine) {
        System.out.println("Refunded Rs " + machine.getBalance());
        machine.resetBalance();
        machine.setState(machine.getIdleState());
    }

    @Override
    public String name() { return "HasCoin"; }
}

class SoldOutState implements State {
    @Override
    public void insertCoin(VendingMachine machine, int amount) {
        System.out.println("Sold out, returning Rs " + amount);
    }

    @Override
    public void selectProduct(VendingMachine machine) { System.out.println("Sold out"); }

    @Override
    public void refund(VendingMachine machine) { System.out.println("Nothing to refund"); }

    @Override
    public String name() { return "SoldOut"; }
}

// Context
class VendingMachine {
    private final State idleState = new IdleState();
    private final State hasCoinState = new HasCoinState();
    private final State soldOutState = new SoldOutState();
    private State currentState;
    private int stock;
    private int balance;
    private final int price;

    public VendingMachine(int stock, int price) {
        this.stock = stock;
        this.price = price;
        this.currentState = stock > 0 ? idleState : soldOutState;
    }

    // actions are delegated to the current state
    public void insertCoin(int amount) { currentState.insertCoin(this, amount); }
    public void selectProduct() { currentState.selectProduct(this); }
    public void refund() { currentState.refund(this); }

    // used by states
    void setState(State state) {
        System.out.println("  [" + currentState.name() + " -> " + state.name() + "]");
        currentState = state;
    }
    State getIdleState() { return idleState; }
    State getHasCoinState() { return hasCoinState; }
    State getSoldOutState() { return soldOutState; }

    void addBalance(int amount) { balance += amount; }
    int getBalance() { return balance; }
    void resetBalance() { balance = 0; }
    int getPrice() { return price; }
    int getStock() { return stock; }
    void dispense() {
        stock--;
        System.out.println("Dispensed 1 item, " + stock + " left");
    }
}

class Main {
    public static void main(String[] args) {
        VendingMachine machine = new VendingMachine(1, 20); // 1 item, Rs 20

        machine.selectProduct();   // Insert coin first
        machine.insertCoin(10);
        machine.selectProduct();   // not enough
        machine.insertCoin(20);
        machine.selectProduct();   // dispensed, change 10, -> SoldOut
        machine.insertCoin(10);    // sold out, returned
    }
}
