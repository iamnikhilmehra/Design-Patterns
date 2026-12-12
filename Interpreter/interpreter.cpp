/*
Interpreter (Behavioral)

Represents the grammar of a small language as classes, one class per rule,
and evaluates sentences by building a tree of these objects (an AST) and
calling interpret() on the root.

- Terminal expression:     a leaf (a number, a variable)
- Non-terminal expression: a rule made of other expressions (a + b, a * b)

Use when: a simple, stable mini-language: rule engines ("age > 18 AND city = Delhi"),
search filters, calculators, feature-flag conditions.
For anything bigger, use a parser generator instead; Interpreter gets slow and
huge as the grammar grows. It's the least asked GoF pattern in interviews.

Example: evaluate "x + 5 * y" with variables from a context.
            Add
           /   \
     Var(x)    Multiply
              /       \
        Constant(5) Var(y)
*/

#include <iostream>
#include <string>
#include <unordered_map>
#include <stdexcept>
using namespace std;

using Context = unordered_map<string, int>;

class Expression {
public:
    virtual int interpret(const Context& context) = 0;
    virtual string toString() = 0;
    virtual ~Expression() = default;
};

// Terminal expressions
class Constant : public Expression {
private:
    int value;

public:
    Constant(int value) { this->value = value; }
    int interpret(const Context& context) override { return value; }
    string toString() override { return to_string(value); }
};

class Variable : public Expression {
private:
    string name;

public:
    Variable(string name) { this->name = name; }
    int interpret(const Context& context) override {
        auto it = context.find(name);
        if (it == context.end()) throw invalid_argument("Unknown variable: " + name);
        return it->second;
    }
    string toString() override { return name; }
};

// Non-terminal expressions (own their children)
class BinaryExpression : public Expression {
protected:
    Expression* left;
    Expression* right;

public:
    BinaryExpression(Expression* left, Expression* right) {
        this->left = left;
        this->right = right;
    }

    // owns raw pointers: copying would delete them twice, so disable copies
    BinaryExpression(const BinaryExpression&) = delete;
    BinaryExpression& operator=(const BinaryExpression&) = delete;

    ~BinaryExpression() override {
        delete left;
        delete right;
    }
};

class Add : public BinaryExpression {
public:
    Add(Expression* left, Expression* right) : BinaryExpression(left, right) {}
    int interpret(const Context& context) override { return left->interpret(context) + right->interpret(context); }
    string toString() override { return "(" + left->toString() + " + " + right->toString() + ")"; }
};

class Subtract : public BinaryExpression {
public:
    Subtract(Expression* left, Expression* right) : BinaryExpression(left, right) {}
    int interpret(const Context& context) override { return left->interpret(context) - right->interpret(context); }
    string toString() override { return "(" + left->toString() + " - " + right->toString() + ")"; }
};

class Multiply : public BinaryExpression {
public:
    Multiply(Expression* left, Expression* right) : BinaryExpression(left, right) {}
    int interpret(const Context& context) override { return left->interpret(context) * right->interpret(context); }
    string toString() override { return "(" + left->toString() + " * " + right->toString() + ")"; }
};

int main() {
    // x + 5 * y
    Expression* expression = new Add(new Variable("x"), new Multiply(new Constant(5), new Variable("y")));

    Context context1 = {{"x", 10}, {"y", 2}};
    Context context2 = {{"x", 1}, {"y", 7}};

    cout << expression->toString() << " with x=10, y=2 -> " << expression->interpret(context1) << endl; // 20
    cout << expression->toString() << " with x=1,  y=7 -> " << expression->interpret(context2) << endl; // 36

    // (a - b) * 2
    Expression* expression2 = new Multiply(new Subtract(new Variable("a"), new Variable("b")), new Constant(2));
    cout << expression2->toString() << " with a=9, b=4 -> " << expression2->interpret({{"a", 9}, {"b", 4}}) << endl; // 10

    try {
        expression2->interpret({{"a", 1}});
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    delete expression;
    delete expression2;
    return 0;
}
