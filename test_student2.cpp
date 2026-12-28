#include "test_helpers.h"

int main() {
    bool ok = true;
    Number a;
    ok &= check("Complex input", a.read("3+2i"));
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    a.print();
    cout.rdbuf(old);
    ok &= check("Complex output", out.str() == "3+2i");
    Matrix m;
    ok &= check("Matrix input", readMatrix(m, "[1 2;3 4]"));
    ok &= check("Square", m.isSquare());
    ok &= check("Matrix output", matrixText(m) == "[1 2;3 4]");
    Matrix bad;
    ok &= check("Unequal rows rejected", !readMatrix(bad, "[1 2;3]"));
    return ok ? 0 : 1;
}
