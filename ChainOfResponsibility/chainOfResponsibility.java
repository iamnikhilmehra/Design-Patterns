/*
Chain of Responsibility (Behavioral)

Passes a request along a chain of handlers. Each handler either handles it
(fully or partly) and/or passes it to the next one. The sender doesn't know
which handler will process it.

Use when: ATM cash dispensing (2000 -> 500 -> 100), leave/expense approval
(manager -> director -> CEO), logging levels, middleware / servlet filters
(auth -> rate limit -> validation -> controller), support ticket escalation.
Real Java example: javax.servlet FilterChain, Spring Security filter chain.

ATM example:
   Rs2000Handler --next--> Rs500Handler --next--> Rs100Handler
   Each handler gives as many of its notes as possible, then passes the rest on.

Note: the ATM first checks canDispense() along the chain, so it never gives
out a partial amount and then fails halfway.
*/

class CashHandler {
    private final int noteValue;
    private int notesAvailable;
    private CashHandler next;

    public CashHandler(int noteValue, int notesAvailable) {
        this.noteValue = noteValue;
        this.notesAvailable = notesAvailable;
    }

    public CashHandler setNext(CashHandler next) {
        this.next = next;
        return next; // lets you chain: a.setNext(b).setNext(c)
    }

    // dry run: can the chain pay this amount with the notes it has?
    public boolean canDispense(int amount) {
        int notes = Math.min(amount / noteValue, notesAvailable);
        int remaining = amount - notes * noteValue;
        if (remaining == 0) return true;
        if (next == null) return false;
        return next.canDispense(remaining);
    }

    public void dispense(int amount) {
        int notes = Math.min(amount / noteValue, notesAvailable);
        if (notes > 0) {
            notesAvailable -= notes;
            System.out.println("  " + notes + " x Rs " + noteValue);
        }
        int remaining = amount - notes * noteValue;
        if (remaining > 0 && next != null) {
            next.dispense(remaining);
        }
    }
}

class ATM {
    private final CashHandler chain;

    public ATM(CashHandler chain) {
        this.chain = chain;
    }

    public void withdraw(int amount) {
        System.out.println("Withdraw Rs " + amount + ":");
        if (amount <= 0 || amount % 100 != 0) {
            System.out.println("  Amount must be a positive multiple of 100");
            return;
        }
        if (!chain.canDispense(amount)) {
            System.out.println("  Cannot dispense this amount with available notes");
            return;
        }
        chain.dispense(amount);
    }
}

class Main {
    public static void main(String[] args) {
        CashHandler rs2000 = new CashHandler(2000, 2);
        CashHandler rs500 = new CashHandler(500, 4);
        CashHandler rs100 = new CashHandler(100, 10);

        rs2000.setNext(rs500).setNext(rs100);

        ATM atm = new ATM(rs2000);
        atm.withdraw(4700);   // 2 x 2000, 1 x 500, 2 x 100
        atm.withdraw(3400);   // only 3 x 500 + 8 x 100 = 2300 left -> rejected, nothing dispensed
        atm.withdraw(1800);   // 3 x 500, 3 x 100
        atm.withdraw(250);    // not a multiple of 100
    }
}
