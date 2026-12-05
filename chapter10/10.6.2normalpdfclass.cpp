#include <cmath>
#include <iostream>
#include <iomanip>
#include <stdexcept>

class NormalPDF {
public:
    explicit NormalPDF(double mu = 0.0, double sigma = 1.0) : mu_(mu), sigma_(sigma) {
        if (sigma <= 0.0) throw std::invalid_argument("sigma must be positive");
    }

    double operator()(double x) const {
        const double z = (x - mu_) / sigma_;
        return std::exp(-0.5 * z * z) / (sigma_ * std::sqrt(2.0 * M_PI));
    }

    
    double integrate(double a, double b, int n = 1000) const {
        if (n % 2) ++n;
        const double h = (b - a) / n;
        double s = (*this)(a) + (*this)(b);
        for (int i = 1; i < n; ++i)
            s += (i % 2 ? 4.0 : 2.0) * (*this)(a + i * h);
        return s * h / 3.0;
    }

private:
    double mu_, sigma_;
};

int main() {
    NormalPDF f;
    std::cout << std::setprecision(16)
              << "Simpson = " << f.integrate(-1.96, 1.96) << '\n'
              << "Exact =   " << std::erf(1.96 / std::sqrt(2.0)) << '\n';
}