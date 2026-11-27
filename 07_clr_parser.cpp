#include <iostream>
#include <string>
using namespace std;

int main() {
    string input;
    cout << "Grammar: S -> CC, C -> cC | d\n";
    cout << "Enter string using c and d: ";
    cin >> input;
    input += '$';

    string action[10][3] = {
        {"", "s3", "s4"},
        {"acc", "", ""},
        {"", "s7", "s8"},
        {"", "s3", "s4"},
        {"", "r3", "r3"},
        {"r1", "", ""},
        {"", "r2", "r2"},
        {"", "s7", "s8"},
        {"r3", "", ""},
        {"r1", "", ""}
    };

    int go[10][2] = {
        {1, 2}, {-1, -1}, {-1, 5}, {-1, 6}, {-1, -1},
        {-1, -1}, {-1, -1}, {-1, 9}, {-1, -1}, {-1, -1}
    };

    int length[] = {0, 2, 2, 1};
    char left[] = {' ', 'S', 'C', 'C'};
    int states[100], top = 0, pos = 0;
    states[0] = 0;
    bool accepted = false, error = false;

    while (!accepted && !error) {
        int state = states[top];
        char a = input[pos];
        int col = (a == '$') ? 0 : (a == 'c') ? 1 : (a == 'd') ? 2 : -1;

        if (col < 0 || action[state][col] == "") {
            error = true;
            break;
        }

        string act = action[state][col];
        if (act == "acc") {
            accepted = true;
        } else if (act[0] == 's') {
            states[++top] = stoi(act.substr(1));
            pos++;
        } else {
            int r = stoi(act.substr(1));
            top -= length[r];
            int nt = (left[r] == 'S') ? 0 : 1;
            int next = go[states[top]][nt];
            if (next == -1) error = true;
            else states[++top] = next;
        }
    }

    cout << (accepted ? "String accepted\n" : "String rejected\n");
    return 0;
}
