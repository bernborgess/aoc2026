#include <bits/stdc++.h>
using namespace std;
#define debug(X) cout << #X << '=' << X << endl
typedef pair<int,int> pii;
typedef long long ll; 

int getPos(char ch) {
    switch (ch) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default:  return 0;
    }
}

int main() {
    unordered_map<char,int> mp;
    string program; getline(cin, program);
    for (char cmd : program) mp[cmd]++;

    int pos = 0; // == r
    // Always get the best color, based on current pos.
    while(!mp.empty()) {
        // Iterate on the map, check the best diff
        int chosenK = 0, chosenCnt = 0; char chosenCmd = '\0';
        for (auto&[cmd,cnt] : mp) {
            int k = getPos(cmd) - pos % 6;
            if (k < 1) k += 6;
            if (chosenK < k) {
                chosenK = k; chosenCmd = cmd; chosenCnt = cnt;
            }
        }
        pos += chosenK + (chosenCnt-1) * 6;
        mp.erase(chosenCmd);
    }

    cout << pos << endl;
    return 0;
}
