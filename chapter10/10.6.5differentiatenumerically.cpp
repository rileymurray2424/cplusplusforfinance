#include <cmath>
#include <functional>
#include <iostream>
#include <numbers>

double differentiateNumerically(std::function<double(double)> f, double x, double h = 1e-5) {
    return (f(x + h) - f(x - h)) / (2 * h);
}

int main() {
    auto phi = [](double t) { return std::exp(-t * t / 2) / std::sqrt(2 * std::numbers::pi); };
    std::cout.precision(12);
    std::cout << differentiateNumerically(phi, 1.0) << '\n';
    std::cout << -phi(1.0) << '\n';
    std::cout << differentiateNumerically([](double t) { return std::sin(t); }, 0.0) << '\n';
}