#include <array>
#include <cstdint>
#include <iostream>

namespace {

constexpr std::int64_t MOD = 1'000'000'007LL;

std::int64_t zero_count(std::int64_t x1, std::int64_t x2, std::int64_t x3, std::int64_t x4) {
    if (x1 < 0 || x2 < 0 || x3 < 0 || x4 < 0) {
        return 0;
    }
    const std::int64_t limits[4] = {x1, x2, x3, x4};
    std::array<std::int64_t, 16> dp{};
    std::array<std::int64_t, 16> next{};
    dp[0] = 1;

    for (int bit = 60; bit >= 0; --bit) {
        next.fill(0);
        for (int mask = 0; mask < 16; ++mask) {
            std::int64_t current = dp[mask];
            if (current == 0) {
                continue;
            }
            for (int abit = 0; abit < 2; ++abit) {
                for (int bbit = 0; bbit < 2; ++bbit) {
                    for (int cbit = 0; cbit < 2; ++cbit) {
                        int dbit = abit ^ bbit ^ cbit;
                        const int bits[4] = {abit, bbit, cbit, dbit};
                        int next_mask = 0;
                        bool ok = true;
                        for (int idx = 0; idx < 4; ++idx) {
                            int limit_bit = static_cast<int>((limits[idx] >> bit) & 1);
                            bool tight = ((mask >> idx) & 1) == 0;
                            int bit_val = bits[idx];
                            if (tight) {
                                if (bit_val > limit_bit) {
                                    ok = false;
                                    break;
                                }
                                if (bit_val < limit_bit) {
                                    next_mask |= (1 << idx);
                                }
                            } else {
                                next_mask |= (1 << idx);
                            }
                        }
                        if (ok) {
                            next[next_mask] += current;
                            if (next[next_mask] >= MOD) {
                                next[next_mask] %= MOD;
                            }
                        }
                    }
                }
            }
        }
        dp = next;
    }

    std::int64_t result = 0;
    for (std::int64_t value : dp) {
        result += value;
        if (result >= MOD) {
            result -= MOD;
        }
    }
    return result;
}

std::int64_t winning_count(std::int64_t x1, std::int64_t x2, std::int64_t x3, std::int64_t x4) {
    if (x1 < 0 || x2 < 0 || x3 < 0 || x4 < 0) {
        return 0;
    }
    std::int64_t total = 1;
    const std::int64_t limits[4] = {x1, x2, x3, x4};
    for (std::int64_t limit : limits) {
        std::int64_t term = (limit % MOD) + 1;
        if (term >= MOD) {
            term -= MOD;
        }
        total = (total * term) % MOD;
    }
    std::int64_t losing = zero_count(x1, x2, x3, x4);
    total -= losing;
    if (total < 0) {
        total += MOD;
    }
    return total;
}

std::int64_t solve_query(const std::array<std::int64_t, 4> &lower,
                         const std::array<std::int64_t, 4> &upper) {
    std::int64_t answer = 0;
    for (int mask = 0; mask < 16; ++mask) {
        std::int64_t args[4];
        for (int idx = 0; idx < 4; ++idx) {
            if ((mask >> idx) & 1) {
                args[idx] = lower[idx] - 1;
            } else {
                args[idx] = upper[idx];
            }
        }
        std::int64_t value = winning_count(args[0], args[1], args[2], args[3]);
        if (__builtin_popcount(mask) & 1) {
            answer -= value;
        } else {
            answer += value;
        }
        answer %= MOD;
    }
    if (answer < 0) {
        answer += MOD;
    }
    return answer;
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int Q;
    if (!(std::cin >> Q)) {
        return 0;
    }

    while (Q--) {
        std::array<std::int64_t, 4> lower{};
        std::array<std::int64_t, 4> upper{};
        for (int i = 0; i < 4; ++i) {
            std::cin >> lower[i] >> upper[i];
        }
        std::cout << solve_query(lower, upper) << '\n';
    }

    return 0;
}
