#include <bits/stdc++.h>
using namespace std;
#define debug(X) cout << #X << " = " << X << ' '

int main() {
    vector<string> G;
    string line;
    while (getline(cin, line)) G.push_back(line);
    int N = G[0].size();

    vector<vector<int>> DP(N, vector<int>(N,0));

    for (int bri = 1; bri < N; bri++) {
        for (int brj = 1; brj < N; brj++) {
            int cnt = 0;

            for (int d = 1; d <= min(bri,brj); d++) {
                int tli = bri - d, tlj = brj - d,
                    tri = tli,     trj = brj,
                    bli = bri,     blj = tlj;
                if (G[tli][tlj] == '#' and
                    G[tri][trj] == '#' and
                    G[bli][blj] == '#' and
                    G[bri][brj] == '#') cnt++;
            }

            DP[bri][brj] = DP[bri-1][brj] +
                DP[bri][brj-1] - DP[bri-1][brj-1]
                + cnt;
        }
    }

    cout << DP[N-1][N-1] << endl;

    return 0;
}
