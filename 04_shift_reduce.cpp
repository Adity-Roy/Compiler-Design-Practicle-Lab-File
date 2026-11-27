#include <iostream>
#include <string>
using namespace std;

int main() {
    string input, st;
    cout << "Grammar: E -> E+E | E*E | i\n";
    cout << "Enter expression (use i for identifier): ";
    cin >> input;

    int pos = 0;
    cout << "\nStack\tInput\tAction\n";

    while (pos < input.size()) {
        st += input[pos++];
        cout << st << "\t" << input.substr(pos) << "\tShift\n";

        bool changed = true;
        while (changed) {
            changed = false;

            if (!st.empty() && st.back() == 'i') {
                st.back() = 'E';
                cout << st << "\t" << input.substr(pos) << "\tReduce E->i\n";
                changed = true;
            } else if (st.size() >= 3 && st.substr(st.size() - 3) == "E+E") {
                st.erase(st.size() - 3);
                st += 'E';
                cout << st << "\t" << input.substr(pos) << "\tReduce E->E+E\n";
                changed = true;
            } else if (st.size() >= 3 && st.substr(st.size() - 3) == "E*E") {
                st.erase(st.size() - 3);
                st += 'E';
                cout << st << "\t" << input.substr(pos) << "\tReduce E->E*E\n";
                changed = true;
            }
        }
    }

    if (st == "E")
        cout << "String accepted\n";
    else
        cout << "String rejected\n";
    return 0;
}
