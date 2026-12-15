// author: Danila "akshin_" Axyonov

#include "testlib.h"

#include <iostream>
#include <utility>
#include <string>
#include <vector>

const int _MAX = 1'000'000'000;

std::vector<std::pair<int, int>> exact(int n, int k, int s);
std::vector<std::pair<int, int>> random_(int n);
std::vector<std::pair<int, int>> boundary(int n, int k);
void shuffle_(std::vector<std::pair<int, int>>& tasks, int n);
void print(int n, int k, const std::vector<std::pair<int, int>>& tasks);

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    std::string mode = argv[1];
    int n = std::stoi(argv[2]),
        k = std::stoi(argv[3]);

    std::vector<std::pair<int, int>> tasks;
    if (mode == "exact") {
        int s = std::stoi(argv[4]);
        ensure(0 <= s and s <= n);

        tasks = exact(n, k, s);
    } else if (mode == "random")
        tasks = random_(n);
    else if (mode == "boundary")
        tasks = boundary(n, k);
    else if (mode == "percent") {
        std::string side = argv[4];
        ensure(side == "pass" or side == "fail");

        int s = (k * n + 99) / 100 - (side == "fail");
        ensure(0 <= s && s <= n);

        tasks = exact(n, k, s);
    } else if (mode == "overflow") {
        ensure(k >= 3);

        tasks.assign(n, { _MAX, _MAX });
    } else // votafa...
        ensure(false);

    print(n, k, tasks);
    return 0;
}

std::vector<std::pair<int, int>> exact(int n, int k, int s) {
    std::vector<std::pair<int, int>> tasks(n);
    for (int i = 0; i < n; ++i)
        tasks[i] = {1, i < s ? k : k + 1};
    shuffle_(tasks, n);
    return tasks;
}

std::vector<std::pair<int, int>> random_(int n) {
    std::vector<std::pair<int, int>> tasks(n);
    for (auto& [a, g] : tasks) {
        a = rnd.next(1, _MAX);
        g = rnd.next(1, _MAX);
    }
    return tasks;
}

std::vector<std::pair<int, int>> boundary(int n, int k) {
    std::vector<std::pair<int, int>> tasks(n);
    int max_a = (_MAX - 1) / k,
        bit = 0;
    for (auto& [a, g] : tasks) {
        a = rnd.next(1, max_a);
        g = k * a + bit;
        bit = 1 - bit;
    }
    shuffle_(tasks, n);
    return tasks;
}

// Fisher-Yates (Knuth) shuffle algorithm
void shuffle_(std::vector<std::pair<int, int>>& tasks, int n) {
    for (int i = n - 1; i > 0; --i)
        std::swap(tasks[i], tasks[rnd.next(0, i)]);
}

void print(int n, int k, const std::vector<std::pair<int, int>>& tasks) {
    std::cout << n << ' ' << k << std::endl;

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            std::cout << ' ';
        std::cout << tasks[i].first;
    }
    std::cout << std::endl;

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            std::cout << ' ';
        std::cout << tasks[i].second;
    }
    std::cout << std::endl;
}
