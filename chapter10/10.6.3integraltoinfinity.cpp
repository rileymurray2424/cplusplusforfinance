#include <cmath>
#include <functional>
#include <iostream>

double integral(std::function<double(double)> f, double a, double b, int n = 1000) {
    double h = (b - a) / n, sum = 0;
    for (int i = 0; i < n; ++i) sum += f(a + (i + 0.5) * h);
    return sum * h;
}

double integralToInfinity(std::function<double(double)> f, double x, int n = 1000) {
    return integral([&](double s) { return f(x + (1 - s) / s) / (s * s); }, 0, 1, n);
}

int main() {
    auto phi = [](double t) { return std::exp(-t * t / 2) / std::sqrt(2 * 3.14159265358979); };
    std::cout.precision(12);
    std::cout << integralToInfinity(phi, 1.96) << '\n';
}