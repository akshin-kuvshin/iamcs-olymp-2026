// author: Danila "akshin_" Axyonov

#include <iostream>
#include <vector>
#include <queue>
using namespace std;
using lli = long long int;

#define pb(elem_)   push_back(elem_)

void solve();

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}

void solve() {
    lli n,
        m,
        k,
        v;
    cin >> n >> m >> k >> v;
    --v;
    vector<vector<lli>> G(n);
    while (m--) {
        lli u,
            w;
        cin >> u >> w;
        --u; --w;
        G[u].pb(w);
        G[w].pb(u);
    }
    vector<lli> canteens(k);
    for (auto& canteen : canteens) {
        cin >> canteen;
        --canteen;
    }

    vector<lli> d(n, -1);
    queue<lli> q;
    for (auto canteen : canteens) {
        d[canteen] = 0;
        q.push(canteen);
    }
    while (not q.empty()) {
        lli u = q.front();
        q.pop();

        if (u == v)
            break;

        for (auto nb : G[u]) {
            if (d[nb] != -1)
                continue;
            d[nb] = d[u] + 1;
            q.push(nb);
        }
    }

    cout << d[v] << '\n';
}
