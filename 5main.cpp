#include <iostream>
#include "5functions.hpp"

int main() {
    int base, exponent;

    if (!(std::cin >> base >> exponent) || exponent < 0) {
        std::cerr << "Expected two integers with exponent >= 0.\n";
        return 1;
    }

    std::cout << mathUtils::power(base, exponent) << '\n';
    return 0;
}
