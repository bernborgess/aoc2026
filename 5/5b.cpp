#include <bits/stdc++.h>
using namespace std;
#define debug(X) cout << #X << '=' << X << ' '

vector<function<int(int)>> fns;
set<int> outcomes;

void apply(int x) {
    for (auto & fn : fns) {
        int y = fn(x);
        if (y > 9999) continue;
        if (outcomes.count(y)) continue;
        outcomes.insert(y);
        apply(y);
    }
}


int main() {
    // Tokenize the buttons into functions 
    string tok;
    while(cin >> tok) {
        if (tok == "[oct]") {
            fns.push_back([](int x)->int{ // [oct]
                return stoi(format("{:o}", x));
            });
            continue;
        } 
        if (tok == "[bksp]") {
            fns.push_back([](int x)->int{ // [bksp]
                string s = to_string(x);
                s.pop_back();
                if (s.size() < 1) s += '0';
                return stoi(s);
            });
            continue;
        } 

        regex single_digit_pat(R"(\[\d\])"); // [9]
        if (regex_match(tok, single_digit_pat)) {
            fns.push_back([tok](int x)->int{
                return x * 10 + (tok[1] - '0');
            });
            continue;
        } 

        regex times_pat(R"(\[\*\d\])");
        if (regex_match(tok, times_pat)) {
            fns.push_back([tok](int x)->int{ // [*9]
                return x * (tok[2] - '0');
            });
            continue;
        }

        regex arrow_pat(R"(\[\d->\d\])"); // [1->9]
        if (regex_match(tok, arrow_pat)) {
            fns.push_back([tok](int x)->int {
                string s = to_string(x);
                for (char&ch : s) {
                    if (ch == tok[1]) ch = tok[4];
                }
                return stoi(s);
            });
            continue;
        }

        regex divide_pat(R"(\[/\d\])"); // [/2]
        if (regex_match(tok, divide_pat)) {
            fns.push_back([tok](int x)->int {
                return x / (tok[2] - '0');
            });
            continue;
        }

        cout << "Couldn't handle " << tok << endl;
    }

    // Call 3 of the functions, register outcomes
    apply(0);

    long long sum = 0;
    for (int outcome : outcomes) sum += outcome;

    cout << sum << endl;

    return 0;
}
