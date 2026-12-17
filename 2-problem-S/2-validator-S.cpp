// author: Danila "akshin_" Axyonov

#include "testlib.h"

const int _MIN    = 1,
          N_MAX   = 100'000,
          H_Q_MAX = 1'000'000'000;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(_MIN, N_MAX, "n");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            inf.readSpace();
        inf.readInt(_MIN, H_Q_MAX, "h_i");
    }
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            inf.readSpace();
        inf.readInt(_MIN, H_Q_MAX, "q_i");
    }
    inf.readEoln();

    inf.readEof();
}
