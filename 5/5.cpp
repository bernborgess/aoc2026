#include <bits/stdc++.h>
using namespace std;
#define debug(X) cout << #X << '=' << X << ' '

vector<function<int(int)>> fns;
set<int> outcomes;

void apply(int x, int fuel) {
    if (fuel <= 0)
        return (void)outcomes.insert(x);
    for (auto &fn : fns)
        apply(fn(x), fuel - 1);
}

int main() {
    // Tokenize the buttons into functions
    string tok;
    while (cin >> tok) {
        if (tok == "[oct]") {
            fns.push_back([](int x) -> int { // [oct]
                return stoi(format("{:o}", x));
            });
        } else if (tok == "[bksp]") {
            fns.push_back([](int x) -> int { // [bksp]
                string s = to_string(x);
                s.pop_back();
                if (s.size() < 1)
                    s += '0';
                return stoi(s);
            });
        } else if (tok[1] == '*') {
            fns.push_back([tok](int x) -> int { // [*9]
                return x * (tok[2] - '0');
            });
        } else if (tok[2] == '-' and tok[3] == '>') {
            fns.push_back([tok](int x) -> int { // [1->8]
                string s = to_string(x);
                for (char &ch : s) {
                    if (ch == tok[1])
                        ch = tok[4];
                }
                return stoi(s);
            });
        } else if (tok[1] == '/') {
            fns.push_back([tok](int x) -> int { // [/2]
                return x / (tok[2] - '0');
            });
        } else if ('0' <= tok[1] and tok[1] <= '9') {
            fns.push_back([tok](int x) -> int { // [9]
                return x * 10 + (tok[1] - '0');
            });
        } else {
            cout << "no parse of " << tok << endl;
        }
    }

    // Call 3 of the functions, register outcomes
    apply(0, 3);

    int sum = 0;
    for (int outcome : outcomes)
        sum += outcome;

    cout << sum << endl;

    return 0;
}
