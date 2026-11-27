#include <iostream>
#include <string>
using namespace std;

int main() {
    string input;
    cout << "Enter expression (use i for identifier): ";
    cin >> input;
    input += '$';

    string stack = "$E";
    int pos = 0;
    bool valid = true;

    while (!stack.empty() && valid) {
        char top = stack.back();
        char look = input[pos];

        if (top == look) {
            stack.pop_back();
            pos++;
        } else {
            string rule = "";
            if (top == 'E' && (look == 'i' || look == '(')) rule = "TA";
            else if (top == 'A' && look == '+') rule = "+TA";
            else if (top == 'A' && (look == ')' || look == '$')) rule = "";
            else if (top == 'T' && (look == 'i' || look == '(')) rule = "FB";
            else if (top == 'B' && look == '*') rule = "*FB";
            else if (top == 'B' && (look == '+' || look == ')' || look == '$')) rule = "";
            else if (top == 'F' && look == 'i') rule = "i";
            else if (top == 'F' && look == '(') rule = "(E)";
            else {
                valid = false;
                continue;
            }

            stack.pop_back();
            for (int i = (int)rule.size() - 1; i >= 0; i--)
                stack.push_back(rule[i]);
        }
    }

    if (valid && pos == input.size() && stack.empty())
        cout << "String accepted\n";
    else
        cout << "String rejected\n";
    return 0;
}
