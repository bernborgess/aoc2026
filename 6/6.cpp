#include <bits/stdc++.h>
#include <cassert>
using namespace std;
#define debug(X) cout << #X << '=' << X << ' '

unordered_map<int, vector<int>> G;

void read_graph() {
    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        int v, w;
        char ch;
        ss >> v >> ch;
        while (ss >> w) {
            G[v].push_back(w);
            G[w].push_back(v);
            ss >> ch;
        }
    }
}

vector<int> corners;
void find_corners() {
    for (auto &[v, ws] : G)
        if (ws.size() == 2)
            corners.push_back(v);
}

unordered_map<int, unordered_map<int, int>> dist;
void bfs(int s) {
    queue<int> q({s});
    dist[s][s] = 0;
    while (not q.empty()) {
        int v = q.front();
        q.pop();
        for (int w : G[v]) {
            if (dist[s].count(w))
                continue;
            dist[s][w] = dist[s][v] + 1;
            q.push(w);
        }
    }
}

int main() {
    read_graph();
    find_corners();

    assert(corners.size() == 4);
    for (int c : corners)
        bfs(c);

    // The middle id is the one that all agree distance
    int middle = -1;
    for (auto [v, _] : G) {
        if (dist[corners[0]][v] == dist[corners[1]][v] and
            dist[corners[1]][v] == dist[corners[2]][v] and
            dist[corners[2]][v] == dist[corners[3]][v])
            middle = v;
    }
    cout << middle << endl;

    return 0;
}
