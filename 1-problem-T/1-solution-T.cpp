// author: Danila "akshin_" Axyonov

#include <iostream>
#include <utility>
#include <vector>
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
    lli n,
        k;
    cin >> n >> k;
    vector<plli> tasks(n);
    for (auto& [a, _] : tasks)
        cin >> a;
    for (auto& [_, g]: tasks)
        cin >> g;

    lli solved = 0;
    for (auto [a, g] : tasks)
        solved += g <= k * a;

    cout << (solved * 100 >= k * n ? "YES" : "NO") << '\n';
}
