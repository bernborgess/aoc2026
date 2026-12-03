#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
typedef long long ll; 
int main() {
    unordered_map<int,int> count;
    string line;
    while (getline(cin, line)) count[stoi(line)]++;

    // Use the priority queue with at most 3 elements
    priority_queue<pii,vector<pii>,greater<pii>> pq;
    priority_queue<pii> pq_least;
    for (auto&[k,v] : count) { 
        pq.push({v,k});
        pq_least.push({v,k});
        while (pq.size() > 3) pq.pop();
        while (pq_least.size() > 3) pq_least.pop();
    }

    // Show who stayed in pq
    ll ans = 1LL;
    ll ans_least = 1LL;
    while (not pq.empty()) {
        ans *= pq.top().second;
        pq.pop();
        ans_least *= pq_least.top().second;
        pq_least.pop();
    }

    cout << "Most: " << ans << endl;
    cout << "Least: " << ans_least << endl;
    return 0;
}
