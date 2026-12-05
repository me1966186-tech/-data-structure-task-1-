
#include <iostream>
#include <string>
using namespace std;

class Stack {
private:
    char arr[100];
    int top;

public:
    Stack() {
        top = -1;
    }

    void push(char x) {
        if (top == 99)
            return;

        arr[++top] = x;
    }

    char pop() {
        if (isEmpty())
            return '\0';

        return arr[top--];
    }

    char peek() {
        if (isEmpty())
            return '\0';

        return arr[top];
    }

    bool isEmpty() {
        return top == -1;
    }

    int precedence(char op) {
        if (op == '+' || op == '-')
            return 1;

        if (op == '*' || op == '/')
            return 2;

        if (op == '^')
            return 3;

        return 0;
    }

    string infixToPostfix(string infix) {
        string postfix = "";

        for (int i = 0; i < infix.length(); i++) {
            char ch = infix[i];

            if ((ch >= 'A' && ch <= 'Z') ||
                (ch >= 'a' && ch <= 'z') ||
                (ch >= '0' && ch <= '9')) {

                postfix += ch;
            }

            else if (ch == '(') {
                push(ch);
            }

            else if (ch == ')') {
                while (!isEmpty() && peek() != '(') {
                    postfix += pop();
                }

                if (!isEmpty())
                    pop();
            }

            else {
                while (!isEmpty() &&
                       peek() != '(' &&
                       (precedence(peek()) > precedence(ch) ||
                       (precedence(peek()) == precedence(ch) && ch != '^'))) {

                    postfix += pop();
                }

                push(ch);
            }
        }

        while (!isEmpty()) {
            postfix += pop();
        }

        return postfix;
    }
};

int main() {
    Stack s;
    string expression;

    cout << "Enter Infix Expression: ";
    cin >> expression;

    cout << "Postfix Expression: "
         << s.infixToPostfix(expression);

    return 0;
}
