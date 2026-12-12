/*
Interpreter (Behavioral)

Represents the grammar of a small language as classes, one class per rule,
and evaluates sentences by building a tree of these objects (an AST) and
calling interpret() on the root.

- Terminal expression:     a leaf (a number, a variable)
- Non-terminal expression: a rule made of other expressions (a + b, a * b)

Use when: a simple, stable mini-language: rule engines ("age > 18 AND city = Delhi"),
search filters, calculators, feature-flag conditions.
Real Java example: java.util.regex.Pattern compiles a regex into a tree it interprets.
For anything bigger, use a parser generator instead; Interpreter gets slow and
huge as the grammar grows. It's the least asked GoF pattern in interviews.

Example: evaluate "x + 5 * y" with variables from a context.
            Add
           /   \
     Var(x)    Multiply
              /       \
        Constant(5) Var(y)
*/

import java.util.*;

interface Expression {
    int interpret(Map<String, Integer> context);
}

// Terminal expressions
class Constant implements Expression {
    private final int value;

    Constant(int value) { this.value = value; }

    @Override
    public int interpret(Map<String, Integer> context) { return value; }

    @Override
    public String toString() { return String.valueOf(value); }
}

class Variable implements Expression {
    private final String name;

    Variable(String name) { this.name = name; }

    @Override
    public int interpret(Map<String, Integer> context) {
        Integer value = context.get(name);
        if (value == null) throw new IllegalArgumentException("Unknown variable: " + name);
        return value;
    }

    @Override
    public String toString() { return name; }
}

// Non-terminal expressions
class Add implements Expression {
    private final Expression left, right;

    Add(Expression left, Expression right) {
        this.left = left;
        this.right = right;
    }

    @Override
    public int interpret(Map<String, Integer> context) { return left.interpret(context) + right.interpret(context); }

    @Override
    public String toString() { return "(" + left + " + " + right + ")"; }
}

class Subtract implements Expression {
    private final Expression left, right;

    Subtract(Expression left, Expression right) {
        this.left = left;
        this.right = right;
    }

    @Override
    public int interpret(Map<String, Integer> context) { return left.interpret(context) - right.interpret(context); }

    @Override
    public String toString() { return "(" + left + " - " + right + ")"; }
}

class Multiply implements Expression {
    private final Expression left, right;

    Multiply(Expression left, Expression right) {
        this.left = left;
        this.right = right;
    }

    @Override
    public int interpret(Map<String, Integer> context) { return left.interpret(context) * right.interpret(context); }

    @Override
    public String toString() { return "(" + left + " * " + right + ")"; }
}

class Main {
    public static void main(String[] args) {
        // x + 5 * y
        Expression expression = new Add(new Variable("x"), new Multiply(new Constant(5), new Variable("y")));

        System.out.println(expression + " with x=10, y=2 -> " + expression.interpret(Map.of("x", 10, "y", 2))); // 20
        System.out.println(expression + " with x=1,  y=7 -> " + expression.interpret(Map.of("x", 1, "y", 7)));  // 36

        // (a - b) * 2
        Expression expression2 = new Multiply(new Subtract(new Variable("a"), new Variable("b")), new Constant(2));
        System.out.println(expression2 + " with a=9, b=4 -> " + expression2.interpret(Map.of("a", 9, "b", 4))); // 10

        try {
            expression2.interpret(Map.of("a", 1));
        } catch (IllegalArgumentException e) {
            System.out.println("Error: " + e.getMessage());
        }
    }
}
