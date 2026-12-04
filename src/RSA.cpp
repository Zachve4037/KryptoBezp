#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>

using namespace boost::multiprecision;
using BigInt = cpp_int;

BigInt power(BigInt a, BigInt b, BigInt n) {
    BigInt result = 1;

    while (b > 0) {
        if (b % 2 == 1) {
            result = (result * a) % n;
        }
        a = (a * a) % n;
        b = b / 2;
    }
    return result;
}

BigInt eulerPhi(BigInt p, BigInt q) {
    return (p - 1) * (q - 1);
}

BigInt extendedGcd(BigInt a, BigInt b,
                   BigInt &x, BigInt &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    BigInt x1, y1;

    BigInt gcd = extendedGcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return gcd;
}

BigInt modInverse(BigInt e, BigInt phi) {
    BigInt x, y;

    BigInt gcd = extendedGcd(e, phi, x, y);

    if (gcd != 1) {
        throw std::runtime_error("Modularna inverzia neexistuje!");
    }

    return (x % phi + phi) % phi;
}

BigInt gcd(BigInt a, BigInt b) {
    while (b != 0) {
        BigInt temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

BigInt pollardRho(BigInt n) {
    if (n % 2 == 0) {
        return 2;
    }

    for (BigInt c = 1; ; ++c) {
        BigInt x = 2;
        BigInt y = 2;
        BigInt d = 1;

        while (d == 1) {
            x = (x * x + c) % n;

            y = (y * y + c) % n;
            y = (y * y + c) % n;

            BigInt difference = x > y ? x - y : y - x;
            d = gcd(difference, n);
        }

        if (d != n) {
            return d;
        }
    }
}

bool factorize(BigInt n, BigInt &p, BigInt &q) {
    BigInt factor = pollardRho(n);

    if (factor == 0 || factor == n) {
        return false;
    }

    p = factor;
    q = n / factor;

    return true;
}

int main() {
    struct RSAExample {
        BigInt n;
        BigInt e;
        BigInt y;
    };

    RSAExample examples[] = {
        {
            BigInt("139357763092439"),
            BigInt("65537"),
            BigInt("43777336010553")
        },
        {
            BigInt("26660317901772261199"),
            BigInt("65537"),
            BigInt("12575241328911977855")
        },
        {
            BigInt("14095235505644163119978717"),
            BigInt("65537"),
            BigInt("1698807337024673366958273")
        },
        {
            BigInt("2620872785180109408347655781687"),
            BigInt("65537"),
            BigInt("1363957964054024847622789702927")
        }
    };

    for (int i = 0; i < 4; ++i) {
        std::cout << "\n========== PRIKLAD " << i + 1
                << " ==========" << std::endl;

        BigInt n = examples[i].n;
        BigInt e = examples[i].e;
        BigInt y = examples[i].y;

        BigInt p, q;

        // 1. Faktorizacia
        if (!factorize(n, p, q)) {
            std::cout << "Faktorizacia zlyhala!" << std::endl;
            continue;
        }

        // 2. Eulerova funkcia
        BigInt phi = eulerPhi(p, q);

        // 3. Privatny exponent
        BigInt d = modInverse(e, phi);

        // 4. Desifrovanie
        BigInt x = power(y, d, n);

        // 5. Vypis vysledkov
        std::cout << "p = " << p << std::endl;
        std::cout << "q = " << q << std::endl;
        std::cout << "n = " << p * q << std::endl;
        std::cout << "phi(n) = " << phi << std::endl;
        std::cout << "e = " << e << std::endl;
        std::cout << "d = " << d << std::endl;
        std::cout << "Povodna sprava x = " << x << std::endl;
    }

    return 0;
}
