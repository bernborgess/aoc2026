#include <bits/stdc++.h>
using namespace std;
#define debug(X) cout << #X << '=' << X << ' '

// The length of the shortest sequence
// that produces s by repetition
int count(string s) {
    int n = s.size();
    for (int l = 1; l < n; l++) {
        string pat(l,'*');
        bool fail = false;
        for (int i = 0; i < n and not fail; i+=l) {
            for (int j = 0; j < min(l, n-i); j++) {
                if (s[i+j] == '?')      continue;
                if (pat[j] == '*')      pat[j] = s[i+j];
                if (s[i+j] != pat[j]) {
                    fail = true;
                    break;
                }
            }
        }
        if (not fail) return l;
    }
    return n;
}

int main() {
    string line;
    int ans = 0;
    while (getline(cin, line)) {
        ans += count(line);
    }
    cout << ans << endl;
    return 0;
}
