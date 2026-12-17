// author: Danila "akshin_" Axyonov

#include "testlib.h"

#include <unordered_set>

const int _MIN  = 1,
          M_MIN = 0,
          _MAX  = 1'000'000;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(_MIN, _MAX, "n");
    inf.readSpace();
    int m = inf.readInt(M_MIN, _MAX, "m");
    inf.readSpace();
    int k = inf.readInt(_MIN, n, "k");
    inf.readSpace();
    inf.readInt(_MIN, n, "v");
    inf.readEoln();

    for (int i = 0; i < m; ++i) {
        inf.readInt(_MIN, n, "u");
        inf.readSpace();
        inf.readInt(_MIN, n, "v");
        inf.readEoln();
    }

    std::unordered_set<int> canteens;
    for (int i = 0; i < k; ++i) {
        if (i > 0)
            inf.readSpace();
        int s = inf.readInt(_MIN, n, "s_i");
        ensure(canteens.insert(s).second);
    }

    inf.readEoln();
    inf.readEof();
}
