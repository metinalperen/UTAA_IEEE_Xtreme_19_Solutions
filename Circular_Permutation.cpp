#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Computes the minimal maximum distance for a chosen orientation
int solveOrientation(const vector<int>& pos, int n, bool reverseOrder) {
	vector<int> mapped;
	mapped.reserve(n);

	for (int person = 1; person <= n; ++person) {
		long long value = pos[person];
		if (reverseOrder) {
			value = (value + (person - 1)) % n;
		} else {
			value = (value - (person - 1)) % n;
			if (value < 0) value += n;
		}
		mapped.push_back(static_cast<int>(value));
	}

	sort(mapped.begin(), mapped.end());

	int maxGap = 0;
	for (int i = 0; i + 1 < n; ++i) {
		maxGap = max(maxGap, mapped[i + 1] - mapped[i]);
	}
	maxGap = max(maxGap, mapped.front() + n - mapped.back());

	int arc = n - maxGap;
	return (arc + 1) / 2;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	if (!(cin >> n)) return 0;

	vector<int> pos(n + 1);
	for (int seat = 0; seat < n; ++seat) {
		int x;
		cin >> x;
		pos[x] = seat;
	}

	int clockwise = solveOrientation(pos, n, false);
	int counterClockwise = solveOrientation(pos, n, true);

	cout << min(clockwise, counterClockwise) << '\n';
	return 0;
}
