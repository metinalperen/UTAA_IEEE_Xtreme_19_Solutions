#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, K;
    if (!(std::cin >> N >> K)) {
        return 0;
    }

    const int BITS = 10; // since A_i < 1024
    std::vector<int> basis(BITS, 0);

    auto insert = [&](int value) {
        for (int bit = BITS - 1; bit >= 0; --bit) {
            if (!((value >> bit) & 1)) {
                continue;
            }
            if (!basis[bit]) {
                basis[bit] = value;
                return;
            }
            value ^= basis[bit];
        }
    };

    for (int i = 0; i < N; ++i) {
        int a;
        std::cin >> a;
        insert(a);
    }

    // Convert the basis to row-echelon form to simplify enumeration.
    for (int bit = BITS - 1; bit >= 0; --bit) {
        if (!basis[bit]) {
            continue;
        }
        for (int lower = bit - 1; lower >= 0; --lower) {
            if (basis[lower] && ((basis[lower] >> bit) & 1)) {
                basis[lower] ^= basis[bit];
            }
        }
    }

    std::vector<int> generators;
    generators.reserve(BITS);
    for (int bit = 0; bit < BITS; ++bit) {
        if (basis[bit]) {
            generators.push_back(basis[bit]);
        }
    }

    std::vector<int> span = {0};
    span.reserve(1u << generators.size());
    for (int g : generators) {
        const std::size_t current = span.size();
        for (std::size_t i = 0; i < current; ++i) {
            span.push_back(span[i] ^ g);
        }
    }

    auto power_k = [&](int value) -> long long {
        long long result = 1;
        long long base = value;
        for (int i = 0; i < K; ++i) {
            result *= base;
        }
        return result;
    };

    __int128 moment_sum = 0;
    for (int value : span) {
        moment_sum += static_cast<__int128>(power_k(value));
    }

    __int128 denom = static_cast<__int128>(span.size());
    __int128 numerator = moment_sum * 100;
    __int128 cents = denom ? (numerator + denom - 1) / denom : 0;

    auto to_string_128 = [](__int128 v) -> std::string {
        if (v == 0) {
            return "0";
        }
        std::string digits;
        while (v > 0) {
            int digit = static_cast<int>(v % 10);
            digits.push_back(static_cast<char>('0' + digit));
            v /= 10;
        }
        std::reverse(digits.begin(), digits.end());
        return digits;
    };

    std::string whole = to_string_128(cents / 100);
    int fractional = static_cast<int>(cents % 100);
    std::cout << whole << '.' << (fractional < 10 ? "0" : "") << fractional;
    return 0;
}
