#include <cassert>
#include <cmath>
#include <iostream>
#include <numbers>

void polarToCartesian(double r, double theta, double* x, double* y) {
    *x = r * std::cos(theta);
    *y = r * std::sin(theta);
}

void testPolarToCartesian() {
    const double tol = 1e-12;
    double x, y;

    polarToCartesian(2, 0, &x, &y);
    assert(std::abs(x - 2) < tol && std::abs(y) < tol);

    polarToCartesian(3, std::numbers::pi / 2, &x, &y);
    assert(std::abs(x) < tol && std::abs(y - 3) < tol);

    polarToCartesian(5, std::atan2(4, 3), &x, &y);
    assert(std::abs(x - 3) < tol && std::abs(y - 4) < tol);

    std::cout << "Tests passed\n";
}

int main() {
    testPolarToCartesian();
}