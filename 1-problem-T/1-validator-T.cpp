// author: Danila "akshin_" Axyonov

#include "testlib.h"

const int _MIN    = 1,
          N_MAX   = 1'000'000,
          K_MAX   = 100,
          A_G_MAX = 1'000'000'000;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(_MIN, N_MAX, "n");
    inf.readSpace();
    inf.readInt(_MIN, K_MAX, "k");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            inf.readSpace();
        inf.readInt(_MIN, A_G_MAX, "a_i");
    }
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            inf.readSpace();
        inf.readInt(_MIN, A_G_MAX, "g_i");
    }
    inf.readEoln();

    inf.readEof();
}
