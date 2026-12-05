#include <cassert>
#include <cmath>
#include <iostream>

struct BlackScholesModel {
    double stockPrice;
    double riskFreeRate;
    double volatility;
    double date = 0.0;
};

class Priceable {
public:
    virtual ~Priceable() = default;
    virtual double price(const BlackScholesModel& model) const = 0;
};

class Stock : public Priceable {
public:
    double price(const BlackScholesModel& model) const override {
        return model.stockPrice;
    }
};

class ZeroCouponBond : public Priceable {
public:
    explicit ZeroCouponBond(double maturity) : maturity_(maturity) {}
    double price(const BlackScholesModel& model) const override {
        return std::exp(-model.riskFreeRate * (maturity_ - model.date));
    }
private:
    double maturity_;
};

int main() {
    BlackScholesModel m{100.0, 0.05, 0.2};

    Stock s;
    ZeroCouponBond b(2.0);

    std::cout << "Stock price = " << s.price(m) << '\n';
    std::cout << "Bond price =  " << b.price(m) << '\n';

}