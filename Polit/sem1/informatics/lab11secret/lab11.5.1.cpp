#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

typedef double (*FuncPtr)(double);

double f(double x) {
    return exp(x) - exp(-x) - 2.0;
}

double df(double x) {
    return exp(x) + exp(-x);
}

double phi(double x) {
    return log(2.0 + exp(-x));
}

double solveNewton(FuncPtr func, FuncPtr deriv, double x0, double eps) {
    double x = x0;
    while (fabs(func(x)) > eps) {
        x = x - func(x) / deriv(x);
    }
    return x;
}

double solveIteration(FuncPtr iterFunc, double x0, double eps) {
    double xPrev = x0;
    double xNext = iterFunc(xPrev);
    while (fabs(xNext - xPrev) > eps) {
        xPrev = xNext;
        xNext = iterFunc(xPrev);
    }
    return xNext;
}

int main() {
    setlocale(LC_ALL, "Russian");

    double a = 0.0, b = 1.0;
    double x0 = (a + b) / 2.0;
    double eps = 1e-6;

    double rootNewton = solveNewton(f, df, x0, eps);
    double rootIter = solveIteration(phi, x0, eps);

    cout << fixed << setprecision(6);
    cout << "Уравнение: e^x - e^(-x) - 2 = 0 на отрезке [0; 1]\n";
    cout << "Точное значение из условия: 0.8814\n\n";
    cout << "Метод Ньютона:   x = " << rootNewton << endl;
    cout << "Метод итераций:  x = " << rootIter << endl;

    return 0;
}