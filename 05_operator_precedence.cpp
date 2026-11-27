#include <iostream>
#include <string>
#include <stack>
using namespace std;

int priority(char op) {
    if (op == '+') return 1;
    if (op == '*') return 2;
    return 0;
}

int main() {
    string input;
    cout << "Enter expression (use i for identifier): ";
    cin >> input;

    stack<char> operators;
    bool expectOperand = true;
    bool valid = true;

    for (char c : input) {
        if (c == 'i') {
            if (!expectOperand) {
                valid = false;
                break;
            }
            expectOperand = false;
        } else if (c == '(') {
            if (!expectOperand) {
                valid = false;
                break;
            }
            operators.push(c);
        } else if (c == ')') {
            if (expectOperand) {
                valid = false;
                break;
            }
            while (!operators.empty() && operators.top() != '(')
                operators.pop();
            if (operators.empty()) {
                valid = false;
                break;
            }
            operators.pop();
            expectOperand = false;
        } else if (c == '+' || c == '*') {
            if (expectOperand) {
                valid = false;
                break;
            }
            while (!operators.empty() && operators.top() != '(' &&
                   priority(operators.top()) >= priority(c))
                operators.pop();
            operators.push(c);
            expectOperand = true;
        } else {
            valid = false;
            break;
        }
    }

    if (expectOperand) valid = false;
    while (!operators.empty()) {
        if (operators.top() == '(') valid = false;
        operators.pop();
    }

    cout << (valid ? "String accepted\n" : "String rejected\n");
    return 0;
}
