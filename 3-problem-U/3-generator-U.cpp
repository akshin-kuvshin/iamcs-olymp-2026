// author: Danila "akshin_" Axyonov

#include "testlib.h"

#include <iostream>
#include <utility>
#include <string>
#include <vector>
#include <numeric>

const int ZERO_MIN = 0,
          ONE_MIN  = 1,
          _MAX     = 1'000'000;

void shuffle_(std::vector<int>& p, int n);
void print(int n, int m, int k, int v, const std::vector<std::pair<int, int>>& edges, const std::vector<int>& s);

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    ensure(argc >= 2);
    std::string mode = argv[1];
    if (mode == "forest")
        ensure(argc == 6);
    else // mode == "random" or mode == "connected" or mode == "tree"
        ensure(argc == 5);
    int n = std::stoi(argv[2]),
        m = std::stoi(argv[3]),
        k = std::stoi(argv[4]);
    ensure(ONE_MIN <= n and n <= _MAX);
    ensure(ZERO_MIN <= m and m <= _MAX);
    ensure(ONE_MIN <= k and k <= n);

    int v = rnd.next(ZERO_MIN, n - 1);

    std::vector<std::pair<int, int>> edges(m);
    if (mode == "random")
        for (auto& [u, v] : edges) {
            u = rnd.next(ZERO_MIN, n - 1);
            v = rnd.next(ZERO_MIN, n - 1);
        }
    else if (mode == "connected" or mode == "tree") {
        ensure(m >= n - 1);
        if (mode == "tree")
            ensure(m == n - 1);

        for (int i = 0; i + 1 < n; ++i) {
            int p = rnd.next(0, i);
            edges[i] = { p, i + 1 };
        }
        for (int i = n - 1; i < m; ++i) {
            auto& [u, v] = edges[i];
            u = rnd.next(ZERO_MIN, n - 1);
            v = rnd.next(ZERO_MIN, n - 1);
        }
    }
    else if (mode == "forest") {
        int c = std::stoi(argv[5]);
        ensure(ONE_MIN <= c and c <= n);
        ensure(m >= n - c);

        std::vector<std::vector<int>> components(c);
        for (int i = 0; i < c; ++i)
            for (long long j = 1LL * i * n / c; j < 1LL * (i + 1) * n / c; ++j)
                components[i].push_back(j);

        int top = 0;
        for (const auto& component : components) {
            int component_size = (int)component.size();
            for (int i = 0; i + 1 < component_size; ++i) {
                int p = rnd.next(ZERO_MIN, i);
                edges[top++] = { component[p], component[i + 1] };
            }
        }
        while (top < m) {
            int component_id = rnd.next(ZERO_MIN, c - 1);
            const auto& component = components[component_id];
            int component_size = (int)component.size();

            auto& [u, v] = edges[top++];
            u = component[rnd.next(ZERO_MIN, component_size - 1)];
            v = component[rnd.next(ZERO_MIN, component_size - 1)];
        }
    } else // votafa...
        ensure(false);

    std::vector<int> s(n);
    std::iota(s.begin(), s.end(), 0);
    shuffle_(s, n);

    print(n, m, k, v, edges, s);
    return 0;
}

// Fisher-Yates (Knuth) shuffle algorithm
void shuffle_(std::vector<int>& p, int n) {
    for (int i = n - 1; i > 0; --i)
        std::swap(p[i], p[rnd.next(ZERO_MIN, i)]);
}

void print(int n, int m, int k, int v, const std::vector<std::pair<int, int>>& edges, const std::vector<int>& s) {
    std::cout << n << ' ' << m << ' ' << k << ' ' << v + 1 << '\n';

    for (auto [u, v_] : edges)
        std::cout << u + 1 << ' ' << v_ + 1 << '\n';

    for (int i = 0; i < k; ++i) {
        if (i > 0)
            std::cout << ' ';
        std::cout << s[i] + 1;
    }
    std::cout << '\n';
}
