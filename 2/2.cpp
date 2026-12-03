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
    string program; getline(cin, program);
    int pos = 0; // == r
    for (char cmd : program) { 
        int k = getPos(cmd) - pos % 6;
        if (k < 1) k += 6;
        pos += k;
    }
    cout << pos << endl;

    return 0;
}
