#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <vector>

struct BlackScholesModel {
    double stockPrice;
    double riskFreeRate;
    double volatility;
    double date = 0.0;

    std::vector<double> generatePath(double maturity, int nSteps, std::mt19937& rng) const {
        std::normal_distribution<double> N(0.0, 1.0);
        double dt = (maturity - date) / nSteps;
        double drift = (riskFreeRate - 0.5 * volatility * volatility) * dt;
        double vol = volatility * std::sqrt(dt);
        std::vector<double> path(nSteps);
        double logS = std::log(stockPrice);
        for (int i = 0; i < nSteps; ++i) {
            logS += drift + vol * N(rng);
            path[i] = std::exp(logS);
        }
        return path;
    }
};

std::mt19937 rng(42);

class Priceable {
public:
    virtual ~Priceable() = default;
    virtual double price(const BlackScholesModel& m) const = 0;
};

double normcdf(double x) { return 0.5 * std::erfc(-x / std::sqrt(2.0)); }

class CallOption : public Priceable {
public:
    CallOption(double strike, double maturity) : K(strike), T(maturity) {}
    double price(const BlackScholesModel& m) const override {
        double S = m.stockPrice, r = m.riskFreeRate, sig = m.volatility, tau = T - m.date;
        double d1 = (std::log(S / K) + (r + 0.5 * sig * sig) * tau) / (sig * std::sqrt(tau));
        double d2 = d1 - sig * std::sqrt(tau);
        return S * normcdf(d1) - K * std::exp(-r * tau) * normcdf(d2);
    }
private:
    double K, T;
};

class BarrierOption : public Priceable {
public:
    BarrierOption(double strike, double barrier, double maturity)
        : K(strike), B(barrier), T(maturity) {}

    double price(const BlackScholesModel& m) const override {
        double total = 0;
        for (int i = 0; i < nScenarios; ++i)
            total += payoff(m.generatePath(T, nSteps, rng));
        return std::exp(-m.riskFreeRate * (T - m.date)) * total / nScenarios;
    }

    static inline int nScenarios = 100000;
    static inline int nSteps = 100;

protected:
    virtual bool isAlive(const std::vector<double>& path) const = 0;
    double payoff(const std::vector<double>& path) const {
        return isAlive(path) ? std::max(path.back() - K, 0.0) : 0.0;
    }
    double K, B, T;
};

class UpAndOutOption : public BarrierOption {
    using BarrierOption::BarrierOption;
    bool isAlive(const std::vector<double>& p) const override {
        return *std::max_element(p.begin(), p.end()) < B;
    }
};

class UpAndInOption : public BarrierOption {
    using BarrierOption::BarrierOption;
    bool isAlive(const std::vector<double>& p) const override {
        return *std::max_element(p.begin(), p.end()) >= B;
    }
};

class DownAndOutOption : public BarrierOption {
    using BarrierOption::BarrierOption;
    bool isAlive(const std::vector<double>& p) const override {
        return *std::min_element(p.begin(), p.end()) > B;
    }
};

class DownAndInOption : public BarrierOption {
    using BarrierOption::BarrierOption;
    bool isAlive(const std::vector<double>& p) const override {
        return *std::min_element(p.begin(), p.end()) <= B;
    }
};

class Portfolio : public Priceable {
public:
    void add(double quantity, std::shared_ptr<Priceable> security) {
        quantities.push_back(quantity);
        securities.push_back(std::move(security));
    }
    double price(const BlackScholesModel& m) const override {
        double total = 0;
        for (size_t i = 0; i < securities.size(); ++i)
            total += quantities[i] * securities[i]->price(m);
        return total;
    }
private:
    std::vector<double> quantities;
    std::vector<std::shared_ptr<Priceable>> securities;
};

int main() {
    BlackScholesModel m{100.0, 0.05, 0.2};
    double K = 100, T = 1.0, upB = 120, downB = 80;

    Portfolio upPair;
    upPair.add(1, std::make_shared<UpAndInOption>(K, upB, T));
    upPair.add(1, std::make_shared<UpAndOutOption>(K, upB, T));

    Portfolio downPair;
    downPair.add(1, std::make_shared<DownAndInOption>(K, downB, T));
    downPair.add(1, std::make_shared<DownAndOutOption>(K, downB, T));

    Portfolio call;
    call.add(1, std::make_shared<CallOption>(K, T));

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Call (Black-Scholes):      " << call.price(m) << '\n';
    std::cout << "UpAndIn + UpAndOut:        " << upPair.price(m) << '\n';
    std::cout << "DownAndIn + DownAndOut:    " << downPair.price(m) << '\n';

    std::cout << "\nError by N:\n";
    for (int n : {1000, 10000, 100000, 1000000}) {
        BarrierOption::nScenarios = n;
        std::cout << "  N = " << std::setw(7) << n << "   error = "
                  << upPair.price(m) - call.price(m) << '\n';
    }
}

// The error is based off of monte carlo noise, it shrinks by 1/sqrt(N). The error never actually reaches zero because they're each priced based on different paths.