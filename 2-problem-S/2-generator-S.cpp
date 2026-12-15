// author: Danila "akshin_" Axyonov

#include "testlib.h"

#include <iostream>
#include <utility>
#include <string>
#include <vector>
#include <algorithm>

const int _MIN             = 1,
          BLOCK_SIZE_MIN   = 2,
          N_MAX            = 100'000,
          H_Q_MAX          = 1'000'000'000,
          BLOCK_SIZE_MAX   = 10,
          PISYAT_DVA_NAHUY = 52,
          D                = 1'000;

void shuffle_(std::vector<int>& h, int n);
void print(int n, const std::vector<int>& h, const std::vector<int>& q);

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    std::string mode = argv[1];
    int n = std::stoi(argv[2]);
    ensure(_MIN <= n and n <= N_MAX);

    std::vector<int> h(n),
                     q(n);
    if (mode == "random") {
        for (auto& h_i : h)
            h_i = rnd.next(_MIN, H_Q_MAX);
        for (auto& q_i : q)
            q_i = rnd.next(_MIN, H_Q_MAX);
    } else if (mode == "equal") {
        int value = rnd.next(_MIN, H_Q_MAX);
        std::fill(h.begin(), h.end(), value);
        for (auto& q_i : q)
            q_i = rnd.next(_MIN, H_Q_MAX);
    } else if (mode == "ties") {
        for (auto& h_i : h)
            h_i = rnd.next(_MIN, PISYAT_DVA_NAHUY);
        for (auto& q_i : q)
            q_i = rnd.next(_MIN, PISYAT_DVA_NAHUY);
    } else if (mode == "increasing" or mode == "permutation") {
        std::generate(h.begin(), h.end(), []() {
            static int i = 1;
            return i++;
        });
        for (auto& q_i : q)
            q_i = rnd.next(_MIN, H_Q_MAX);
        if (mode == "permutation")
            shuffle_(h, n);
    } else if (mode == "decreasing") {
        std::generate(h.begin(), h.end(), [n]() {
            static int i = n;
            return i++;
        });
        for (auto& q_i : q)
            q_i = rnd.next(_MIN, H_Q_MAX);
    } else if (mode == "blocks") {
        int block_size = rnd.next(BLOCK_SIZE_MIN, BLOCK_SIZE_MAX);
        std::generate(h.begin(), h.end(), [block_size]() {
            static int i = 0;
            return i++ / block_size + 1;
        });
        for (auto& q_i : q)
            q_i = rnd.next(_MIN, H_Q_MAX);
    } else if (mode == "all") {
        for (auto& h_i : h)
            h_i = rnd.next(_MIN, H_Q_MAX);
        std::fill(q.begin(), q.end(), H_Q_MAX);
    } else if (mode == "none") {
        std::fill(h.begin(), h.end(), H_Q_MAX);
        std::fill(q.begin(), q.end(), _MIN);
    } else if (mode == "max") {
        for (auto& h_i : h)
            h_i = rnd.next(H_Q_MAX - D, H_Q_MAX);
        for (auto& q_i : q)
            q_i = rnd.next(H_Q_MAX - D, H_Q_MAX);
    } else // votafa...
        ensure(false);

    print(n, h, q);
    return 0;
}

// Fisher-Yates (Knuth) shuffle algorithm
void shuffle_(std::vector<int>& h, int n) {
    for (int i = n - 1; i > 0; --i)
        std::swap(h[i], h[rnd.next(0, i)]);
}

void print(int n, const std::vector<int>& h, const std::vector<int>& q) {
    std::cout << n << std::endl;

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            std::cout << ' ';
        std::cout << h[i];
    }
    std::cout << std::endl;

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            std::cout << ' ';
        std::cout << q[i];
    }
    std::cout << std::endl;
}
