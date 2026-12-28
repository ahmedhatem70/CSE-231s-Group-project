#pragma once
#include <sstream>
#define MATRIX_TEST
#include "matrix.cpp"

inline bool readMatrix(Matrix& m, const string& input) {
    istringstream in(input + "\n");
    streambuf* old = cin.rdbuf(in.rdbuf());
    bool ok = m.read();
    cin.rdbuf(old);
    cin.clear();
    return ok;
}

inline string matrixText(const Matrix& m) {
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    m.print();
    cout.rdbuf(old);
    return out.str();
}

inline bool check(const string& label, bool passed) {
    cout << label << ": " << (passed ? "PASS" : "FAIL") << endl;
    return passed;
}
