#include "test_helpers.h"

bool testRun(const string& input, const string& expected) {
    istringstream in(input);
    ostringstream out;
    streambuf* oldIn = cin.rdbuf(in.rdbuf());
    streambuf* oldOut = cout.rdbuf(out.rdbuf());
    bool success = run();
    if (!success) cout << "ERROR";
    cin.rdbuf(oldIn);
    cin.clear();
    cout.rdbuf(oldOut);
    return out.str() == expected;
}

int main() {
    bool ok = true;
    ok &= check("Addition through run", testRun("[1 2]\n+\n[3 4]\n", "[4 6]"));
    ok &= check("Power through run", testRun("[2]\n^\n3\n", "[8]"));
    ok &= check("Transpose through run", testRun("[1 2]\nT\n", "[1;2]"));
    ok &= check("Invalid dimensions", testRun("[1 2]\n+\n[3]\n", "ERROR"));
    ok &= check("Invalid operator", testRun("[1]\n?\n", "ERROR"));
    return ok ? 0 : 1;
}
