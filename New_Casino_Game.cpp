#include <iostream>

constexpr long long MOD = 998244353LL;

long long mod_pow(long long base, long long exp) {
	long long result = 1 % MOD;
	base %= MOD;
	while (exp > 0) {
		if (exp & 1LL) {
			result = (result * base) % MOD;
		}
		base = (base * base) % MOD;
		exp >>= 1LL;
	}
	return result;
}

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int T;
	if (!(std::cin >> T)) {
		return 0;
	}
	while (T--) {
		long long N;
		std::cin >> N;
		if (N % 2 == 0) {
			std::cout << 0;
		} else {
			long long inv = mod_pow(N % MOD, MOD - 2);
			std::cout << inv;
		}
		if (T) {
			std::cout << '\n';
		}
	}
	return 0;
}
