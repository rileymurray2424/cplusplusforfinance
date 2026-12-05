#include <cmath>
#include <iostream>

struct Pair {
    double x;
    double y;
};

double meanDistance(const Pair* pairs, int n) {
    double total = 0;
    for (int i = 0; i < n; ++i)
        total += std::sqrt(pairs[i].x * pairs[i].x + pairs[i].y * pairs[i].y);
    return total / n;
}

int main() {
    Pair pairs[] = {{3, 4}, {6, 8}, {0, 1}};
    std::cout << meanDistance(pairs, 3) << '\n';
}