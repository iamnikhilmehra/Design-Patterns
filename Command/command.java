/*
Command (Behavioral)

Wraps a request (an action + its receiver + its arguments) into an object.
Because the request is now an object, you can store it, queue it, log it,
and undo it.

Use when: undo/redo (editors), remote controls / smart home buttons,
job queues, macro recording, transactional operations.
Real Java example: Runnable submitted to an ExecutorService is a command.

   Invoker (RemoteControl) ---holds---> Command ---calls---> Receiver (Light, AC)
                                   execute() / undo()

The remote doesn't know what a Light or AC is. It only knows Command.
*/

import java.util.*;

// Receivers: the objects that actually do the work
class Light {
    public void on() { System.out.println("Light is ON"); }
    public void off() { System.out.println("Light is OFF"); }
}

class AirConditioner {
    private int temperature = 24;

    public void setTemperature(int t) {
        temperature = t;
        System.out.println("AC set to " + temperature + " C");
    }

    public int getTemperature() { return temperature; }
}

// Command interface
interface Command {
    void execute();
    void undo();
}

class LightOnCommand implements Command {
    private final Light light;

    public LightOnCommand(Light light) { this.light = light; }

    @Override
    public void execute() { light.on(); }

    @Override
    public void undo() { light.off(); }
}

class LightOffCommand implements Command {
    private final Light light;

    public LightOffCommand(Light light) { this.light = light; }

    @Override
    public void execute() { light.off(); }

    @Override
    public void undo() { light.on(); }
}

class SetTemperatureCommand implements Command {
    private final AirConditioner ac;
    private final int newTemperature;
    private int previousTemperature; // remembered so undo can restore it

    public SetTemperatureCommand(AirConditioner ac, int newTemperature) {
        this.ac = ac;
        this.newTemperature = newTemperature;
    }

    @Override
    public void execute() {
        previousTemperature = ac.getTemperature();
        ac.setTemperature(newTemperature);
    }

    @Override
    public void undo() { ac.setTemperature(previousTemperature); }
}

// Invoker
class RemoteControl {
    private final Map<String, Command> buttons = new HashMap<>();
    private final Deque<Command> history = new ArrayDeque<>();

    public void setButton(String button, Command command) {
        buttons.put(button, command);
    }

    public void press(String button) {
        Command command = buttons.get(button);
        if (command == null) {
            System.out.println("Button " + button + " not configured");
            return;
        }
        command.execute();
        history.push(command);
    }

    public void undo() {
        if (history.isEmpty()) {
            System.out.println("Nothing to undo");
            return;
        }
        System.out.print("Undo: ");
        history.pop().undo();
    }
}

class Main {
    public static void main(String[] args) {
        Light light = new Light();
        AirConditioner ac = new AirConditioner();

        RemoteControl remote = new RemoteControl();
        remote.setButton("1", new LightOnCommand(light));
        remote.setButton("2", new LightOffCommand(light));
        remote.setButton("3", new SetTemperatureCommand(ac, 18));

        remote.press("1");   // Light ON
        remote.press("3");   // AC 18
        remote.undo();       // AC back to 24
        remote.undo();       // Light OFF
        remote.undo();       // Nothing to undo
    }
}
