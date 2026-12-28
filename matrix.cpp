#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
using namespace std;

const int SIZE = 100;

// returns the digit value of a character, or -1 if it is not a digit
int digit(char c) {
    switch (c) {
    case '0': return 0;
    case '1': return 1;
    case '2': return 2;
    case '3': return 3;
    case '4': return 4;
    case '5': return 5;
    case '6': return 6;
    case '7': return 7;
    case '8': return 8;
    case '9': return 9;
    default: return -1;
    }
}

// converts a string to a number, returns false if the string is wrong
bool toFloat(string s, float& x) {
    int n = s.length();
    int i = 0;
    double value = 0, place = 1, sign = 1;
    bool dot = false, found = false;

    if (n > 0 && (s[0] == '+' || s[0] == '-')) {
        if (s[0] == '-') sign = -1;
        i = 1;
    }
    for (; i < n; i++) {
        if (s[i] == '.' && !dot)
            dot = true;
        else {
            int d = digit(s[i]);
            if (d == -1) return false;
            found = true;
            if (dot) {
                place = place / 10;
                value = value + d * place;
            }
            else
                value = value * 10 + d;
        }
    }
    x = sign * value;
    return found;
}

bool isZero(double x) {
    return fabs(x) < 0.00005;
}

// prints up to 4 decimals without extra zeros
void printFloat(double x) {
    if (isZero(x)) {
        cout << "0";
        return;
    }
    int decimals = 0;
    if (fabs(x) < 1e14) {
        long long n = static_cast<long long>(fabs(x) * 10000 + 0.5);
        if (n % 10000 != 0) decimals = 1;
        if (n % 1000 != 0) decimals = 2;
        if (n % 100 != 0) decimals = 3;
        if (n % 10 != 0) decimals = 4;
    }
    cout << fixed << setprecision(decimals) << x;
}

// a complex number
class Number {
private:
    float re, im;
public:
    Number() { re = 0; im = 0; }
    Number(float r, float i) { re = r; im = i; }

    Number add(const Number& o) const { return Number(re + o.re, im + o.im); }
    Number sub(const Number& o) const { return Number(re - o.re, im - o.im); }
    Number mult(const Number& o) const {
        return Number(re * o.re - im * o.im, re * o.im + im * o.re);
    }
    Number divide(const Number& o) const {
        float d = o.re * o.re + o.im * o.im;
        return Number((re * o.re + im * o.im) / d, (im * o.re - re * o.im) / d);
    }
    double size() const { return sqrt(re * re + im * im); }

    // accepts: 3   2i   -i   3+2i   3-i
    bool read(string s) {
        int n = s.length();
        if (s[n - 1] != 'i' && s[n - 1] != 'j') {
            im = 0;
            return toFloat(s, re);
        }
        s = s.substr(0, n - 1);     // remove the i
        n--;
        int pos = 0;                // where the imaginary part starts
        for (int k = 1; k < n; k++)
            if (s[k] == '+' || s[k] == '-') pos = k;

        string a = "0", b = s;
        if (pos > 0) {
            a = s.substr(0, pos);
            b = s.substr(pos);
        }
        if (b == "" || b == "+") b = "1";
        if (b == "-") b = "-1";
        return toFloat(a, re) && toFloat(b, im);
    }

    void print() const {
        if (isZero(im))
            printFloat(re);
        else {
            if (!isZero(re)) {
                printFloat(re);
                if (im > 0) cout << "+";
            }
            printFloat(im);
            cout << "i";
        }
    }
};

class Matrix {
private:
    int rows, cols;
    Number v[SIZE][SIZE];
public:
    Matrix() { rows = 0; cols = 0; }

    bool isSquare() const { return rows == cols; }

    bool read() {
        string line, word = "";
        getline(cin, line);
        int n = line.length();
        if (n < 3 || line[0] != '[' || line[n - 1] != ']') return false;

        rows = 0;
        int count = 0;          // numbers in the current row
        for (int i = 1; i < n; i++) {
            bool endRow = (line[i] == ';' || i == n - 1);
            if (line[i] != ' ' && !endRow) {
                word = word + line[i];
                continue;
            }
            if (word != "") {
                if (rows == SIZE || count == SIZE) return false;
                if (!v[rows][count].read(word)) return false;
                count++;
                word = "";
            }
            if (endRow) {
                if (count == 0 || (rows > 0 && count != cols)) return false;
                cols = count;
                rows++;
                count = 0;
            }
        }
        return true;
    }

    void print() const {
        cout << "[";
        for (int i = 0; i < rows; i++) {
            if (i > 0) cout << ";";
            for (int j = 0; j < cols; j++) {
                if (j > 0) cout << " ";
                v[i][j].print();
            }
        }
        cout << "]";
    }

    // sign is '+' or '-'
    bool addSub(const Matrix& other, char sign) {
        if (rows != other.rows || cols != other.cols) return false;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++) {
                if (sign == '+') v[i][j] = v[i][j].add(other.v[i][j]);
                else v[i][j] = v[i][j].sub(other.v[i][j]);
            }
        return true;
    }

    bool multiply(const Matrix& other, Matrix& result) const {
        if (cols != other.rows) return false;
        Matrix temp;
        temp.rows = rows;
        temp.cols = other.cols;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < other.cols; j++)
                for (int k = 0; k < cols; k++)
                    temp.v[i][j] = temp.v[i][j].add(v[i][k].mult(other.v[k][j]));
        result = temp;
        return true;
    }

    void transpose(Matrix& result) const {
        result.rows = cols;
        result.cols = rows;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.v[j][i] = v[i][j];
    }

    // returns the determinant and puts the inverse in inv
    // (this matrix is changed, and it must be square)
    Number solve(Matrix& inv) {
        inv.rows = rows;
        inv.cols = rows;
        double biggest = 0;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < rows; j++) {
                if (i == j) inv.v[i][j] = Number(1, 0);
                else inv.v[i][j] = Number(0, 0);
                if (v[i][j].size() > biggest) biggest = v[i][j].size();
            }

        Number det(1, 0);
        for (int c = 0; c < rows; c++) {
            int p = c;          // row with the largest value in this column
            for (int i = c + 1; i < rows; i++)
                if (v[i][c].size() > v[p][c].size()) p = i;
            if (v[p][c].size() <= biggest * rows * 1e-7) return Number(0, 0);

            if (p != c) {       // swap the two rows
                for (int j = 0; j < rows; j++) {
                    Number temp = v[p][j];
                    v[p][j] = v[c][j];
                    v[c][j] = temp;
                    temp = inv.v[p][j];
                    inv.v[p][j] = inv.v[c][j];
                    inv.v[c][j] = temp;
                }
                det = det.mult(Number(-1, 0));
            }

            Number pivot = v[c][c];
            det = det.mult(pivot);
            for (int j = 0; j < rows; j++) {
                v[c][j] = v[c][j].divide(pivot);
                inv.v[c][j] = inv.v[c][j].divide(pivot);
            }

            for (int i = 0; i < rows; i++) {
                if (i == c) continue;
                Number f = v[i][c];
                for (int j = 0; j < rows; j++) {
                    v[i][j] = v[i][j].sub(f.mult(v[c][j]));
                    inv.v[i][j] = inv.v[i][j].sub(f.mult(inv.v[c][j]));
                }
            }
        }
        return det;
    }
};

// does the whole program, returns false if there is any error
bool run() {
    Matrix a, b, r;
    string op;

    if (!a.read()) return false;
    getline(cin, op);

    if (op == "+" || op == "-") {
        if (!b.read() || !a.addSub(b, op[0])) return false;
        a.print();
    }
    else if (op == "*") {
        if (!b.read() || !a.multiply(b, r)) return false;
        r.print();
    }
    else if (op == "/") {
        if (!b.read() || !b.isSquare()) return false;
        if (b.solve(r).size() == 0) return false;
        if (!a.multiply(r, r)) return false;
        r.print();
    }
    else if (op == "^") {
        string s;
        getline(cin, s);
        int n = s.length();
        if (n == 0 || n > 9 || !a.isSquare()) return false;
        int power = 0;
        for (int i = 0; i < n; i++) {
            if (digit(s[i]) == -1) return false;
            power = power * 10 + digit(s[i]);
        }
        if (power == 0) return false;
        r = a;
        for (int i = 1; i < power; i++)
            r.multiply(a, r);
        r.print();
    }
    else if (op == "T") {
        a.transpose(r);
        r.print();
    }
    else if (op == "D") {
        if (!a.isSquare()) return false;
        a.solve(r).print();
    }
    else if (op == "I") {
        if (!a.isSquare() || a.solve(r).size() == 0) return false;
        r.print();
    }
    else
        return false;

    return true;
}

#ifndef MATRIX_TEST
int main() {
    if (!run())
        cout << "ERROR";
    return 0;
}
#endif

