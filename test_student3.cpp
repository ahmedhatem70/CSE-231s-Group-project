#include "test_helpers.h"

int main() {
    bool ok = true;
    Matrix a, b, r;
    ok &= check("Read A and B", readMatrix(a, "[1 2;3 4]") && readMatrix(b, "[1 0;0 1]"));
    ok &= check("Addition", a.addSub(b, '+') && matrixText(a) == "[2 2;3 5]");
    ok &= check("Subtraction", a.addSub(b, '-') && matrixText(a) == "[1 2;3 4]");
    ok &= check("Multiplication", a.multiply(b, r) && matrixText(r) == "[1 2;3 4]");
    a.transpose(r);
    ok &= check("Transpose", matrixText(r) == "[1 3;2 4]");
    Number det = a.solve(r);
    ok &= check("Determinant", fabs(det.size() - 2) < 0.0001);
    ok &= check("Inverse", matrixText(r) == "[-2 1;1.5 -0.5]");
    return ok ? 0 : 1;
}
