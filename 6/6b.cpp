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

// My own cartesian coordinate system [x,y]
unordered_map<int, pair<int, int>> cart;

vector<int> border;
void find_border() {
    int v = corners[0], y = 0;
    cart[v] = {0, y++};
    border.push_back(v);

    v = G[v][0]; // Any direction from the corner is on the border
    cart[v] = {0, y++};
    border.push_back(v);

    // Until the other corner is found
    while (G[v].size() != 2) {
        // Find the neighbor of v that has <4 edges and wasn't seen yet.
        // ? There's exactly one...on the border
        for (auto w : G[v]) {
            if (G[w].size() == 4 or cart.count(w))
                continue;

            // Register the coordinates
            v = w;
            cart[v] = {0, y++};
            border.push_back(v);
        }
    }
}

// Walks to the right assigning coordinates on the grid
void bfs() {
    queue<int> q;
    for (auto b : border)
        q.push(b);

    while (not q.empty()) {
        int v = q.front();
        q.pop();
        auto [x, y] = cart[v];

        for (int w : G[v]) {
            if (cart.count(w))
                continue;

            // A neighbor of v has the same y, and x + 1
            cart[w] = {x + 1, y};
            q.push(w);
        }
    }
}

int main() {
    read_graph();

    find_corners();
    assert(corners.size() == 4);

    // From a corner, register the border
    find_border();

    // Perform bfs multisource from the borders assigning cart
    bfs();

    // Try combinations of the pattern until one agrees for all facts
    unordered_map<int, pair<int, int>> facts = {
        /* example
        {1, {11, 20}},
        {2, {10, 22}},
        {3, {12, 20}},
        */
        {1, {47, 30}},
        {2, {29, 59}},
        {3, {56, 35}},
    };

    // bits are (invert,plus_x,plus_y)
    int config = 0b000, k, l;
    // Test each config until one agrees for all facts
    while (config < 8) {
        bool invert = config & 1, //
            plus_x = config & 2,  //
            plus_y = config & 4;

        // (i,j) == (k+x,l+y)
        // => k = i - x; l = j - l
        vector<int> ks, ls;
        for (int d : {1, 2, 3}) {
            auto [x, y] = cart[d];
            auto [i, j] = facts[d];

            int k = invert ? j : i;
            int l = invert ? i : j;
            k += plus_x ? -x : x;
            l += plus_y ? -y : y;

            ks.push_back(k);
            ls.push_back(l);
        }

        if (ks[0] == ks[1] and ks[1] == ks[2] and //
            ls[0] == ls[1] and ls[1] == ls[2]) {  // A match!
            k = ks[0];
            l = ls[0];
            break;
        }

        config++;
    }

    assert(config < 8);

    bool invert = config & 1, //
        plus_x = config & 2,  //
        plus_y = config & 4;

    // Apply the config we found to 2026 (7)
    auto [x, y] = cart[/*7*/ 2026];

    int i = k, j = l;
    i += plus_x ? x : -x;
    j += plus_y ? y : -y;
    if (invert)
        swap(i, j);

    cout << i << ',' << j << endl;

    return 0;
}
