// author: Danila "akshin_" Axyonov

#include <iostream>
#include <utility>
#include <vector>
#include <set>
using namespace std;
using lli = long long int;
using plli = pair<lli, lli>;

void solve();

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}

void solve() {
    lli n;
    cin >> n;
    set<plli> s;
    for (lli j = 0; j < n; ++j) {
        lli h;
        cin >> h;
        s.insert({h, j});
    }
    vector<lli> q(n);
    for (auto& q_i : q)
        cin >> q_i;

    vector<lli> p(n);
    lli solved = 0;
    for (lli i = 0; i < n; ++i) {
        auto ptr = s.begin();
        if (ptr->second == i and s.size() >= 2)
            ++ptr;
        auto [h, j] = *ptr;
        s.erase(ptr);

        p[i] = j;
        solved += h <= q[i];
    }

    for (auto p_i : p)
        cout << p_i + 1 << ' ';
    cout << '\n' << solved << '\n';
}
