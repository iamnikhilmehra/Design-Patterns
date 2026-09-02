import java.util.*;
import java.lang.*;
import java.io.*;

interface Logistics {
    void send();
}

class Road implements Logistics {
    @Override
    public void send() {
        System.out.println("Send via Road");
    }
}

class Air implements Logistics {
    @Override
    public void send() {
        System.out.println("Send via Air");
    }
}

class Train implements Logistics {
    @Override
    public void send() {
        System.out.println("Send via Train");
    }
}

class LogisticsFactory {

    public static Logistics getLogistics(String mode) {

        if (mode.equals("Road")) {
            return new Road();
        } 
        else if (mode.equals("Train")) {
            return new Train();
        }

        return new Air();
    }
}

class LogisticsService {

    public void send(String mode) {
        Logistics logistics = LogisticsFactory.getLogistics(mode);
        logistics.send();
    }
}

class Main {

    public static void main(String[] args) {

        LogisticsService logisticsService = new LogisticsService();

        logisticsService.send("Train");
    }
}
