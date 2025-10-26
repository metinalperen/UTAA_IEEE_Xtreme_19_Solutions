#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, K;
    if (!(std::cin >> n >> K)) {
        return 0;
    }

    std::vector<int> values(n);
    int maxValue = 0;
    for (int i = 0; i < n; ++i) {
        std::cin >> values[i];
        if (values[i] > maxValue) {
            maxValue = values[i];
        }
    }

    int maxBit = 0;
    while ((1 << maxBit) <= maxValue) {
        ++maxBit;
    }
    int levels = maxBit + 1;

    std::vector<std::vector<long long>> accum(levels, std::vector<long long>(K + 1, 0));
    std::vector<int> ones;
    ones.reserve(n);

    for (int level = 0; level < levels; ++level) {
        int threshold = 1 << level;
        ones.clear();

        for (int idx = 0; idx < n; ++idx) {
            if (values[idx] >= threshold) {
                ones.push_back(idx + 1);
            }

            int count = static_cast<int>(ones.size());
            int limit = count < K ? count : K;
            long long rpos = static_cast<long long>(idx + 1);

            for (int k = 1; k <= limit; ++k) {
                int p = ones[count - k];
                long long lenSum = 1LL * p * (rpos + 1) - 1LL * p * (p + 1) / 2;
                accum[level][k] += lenSum;
            }
        }
    }

    std::vector<long long> result(K + 1, 0);
    for (int level = 0; level < levels - 1; ++level) {
        for (int k = 1; k <= K; ++k) {
            long long diff = accum[level][k] - accum[level + 1][k];
            if (diff != 0) {
                result[k] += diff * level;
            }
        }
    }

    for (int k = 1; k <= K; ++k) {
        if (k > 1) {
            std::cout << ' ';
        }
        std::cout << result[k];
    }
    std::cout << '\n';
    return 0;
}
