#include "test_helpers.h"

int main() {
    bool ok = true;
    float x = 0;
    ok &= check("digit", digit('7') == 7 && digit('a') == -1);
    ok &= check("toFloat", toFloat("-2.5", x) && x == -2.5f);
    ok &= check("Invalid number", !toFloat("abc", x));
    ok &= check("isZero", isZero(0.00001) && !isZero(1));
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    printFloat(3.14);
    cout.rdbuf(old);
    ok &= check("printFloat", out.str() == "3.14");
    return ok ? 0 : 1;
}
