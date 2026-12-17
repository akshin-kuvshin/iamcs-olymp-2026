// author: Danila "akshin_" Axyonov

#include "testlib.h"

#include <iostream>
#include <utility>
#include <string>
#include <vector>

const int ZERO_MIN = 0,
          _MIN     = 1,
          N_MAX    = 1'000'000,
          K_MAX    = 100,
          A_G_MAX  = 1'000'000'000;

std::vector<std::pair<int, int>> exact(int n, int k, int s);
std::vector<std::pair<int, int>> random_(int n);
std::vector<std::pair<int, int>> boundary(int n, int k);
void shuffle_(std::vector<std::pair<int, int>>& tasks, int n);
void print(int n, int k, const std::vector<std::pair<int, int>>& tasks);

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    ensure(4 <= argc and argc <= 5);
    std::string mode = argv[1];
    int n = std::stoi(argv[2]),
        k = std::stoi(argv[3]);
    ensure(_MIN <= n and n <= N_MAX);
    ensure(_MIN <= k and k <= K_MAX);

    std::vector<std::pair<int, int>> tasks;
    if (mode == "exact") {
        ensure(argc == 5);
        int s = std::stoi(argv[4]);
        ensure(0 <= s and s <= n);

        tasks = exact(n, k, s);
    } else if (mode == "random")
        tasks = random_(n);
    else if (mode == "boundary")
        tasks = boundary(n, k);
    else if (mode == "percent") {
        ensure(argc == 5);
        std::string side = argv[4];
        ensure(side == "fail" or side == "pass");

        int s = (k * n + 99) / 100 - (side == "fail");
        ensure(0 <= s && s <= n);

        tasks = exact(n, k, s);
    } else if (mode == "overflow") {
        ensure(k >= 3);

        tasks.assign(n, { A_G_MAX, A_G_MAX });
    } else // votafa...
        ensure(false);

    print(n, k, tasks);
    return 0;
}

std::vector<std::pair<int, int>> exact(int n, int k, int s) {
    std::vector<std::pair<int, int>> tasks(n);
    for (int i = 0; i < n; ++i)
        tasks[i] = { 1, i < s ? k : k + 1 };
    shuffle_(tasks, n);
    return tasks;
}

std::vector<std::pair<int, int>> random_(int n) {
    std::vector<std::pair<int, int>> tasks(n);
    for (auto& [a, g] : tasks) {
        a = rnd.next(_MIN, A_G_MAX);
        g = rnd.next(_MIN, A_G_MAX);
    }
    return tasks;
}

std::vector<std::pair<int, int>> boundary(int n, int k) {
    std::vector<std::pair<int, int>> tasks(n);
    int max_a = (A_G_MAX - 1) / k,
        bit = 0;
    for (auto& [a, g] : tasks) {
        a = rnd.next(_MIN, max_a);
        g = k * a + bit;
        bit = 1 - bit;
    }
    shuffle_(tasks, n);
    return tasks;
}

// Fisher-Yates (Knuth) shuffle algorithm
void shuffle_(std::vector<std::pair<int, int>>& tasks, int n) {
    for (int i = n - 1; i > 0; --i)
        std::swap(tasks[i], tasks[rnd.next(ZERO_MIN, i)]);
}

void print(int n, int k, const std::vector<std::pair<int, int>>& tasks) {
    std::cout << n << ' ' << k << '\n';

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            std::cout << ' ';
        std::cout << tasks[i].first;
    }
    std::cout << '\n';

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            std::cout << ' ';
        std::cout << tasks[i].second;
    }
    std::cout << '\n';
}
