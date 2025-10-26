#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) {
        return 0;
    }

    vector<long long> arr(n);
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    for (int qi = 0; qi < q; ++qi) {
        long long x;
        cin >> x;

        auto left_it = lower_bound(arr.begin(), arr.end(), x);
        if (left_it == arr.end() || *left_it != x) {
            cout << "-1 -1";
        } else {
            auto right_it = upper_bound(left_it, arr.end(), x);
            int left_idx = static_cast<int>(left_it - arr.begin()) + 1;
            int right_idx = static_cast<int>(right_it - arr.begin());
            cout << left_idx << ' ' << right_idx;
        }

        if (qi + 1 < q) {
            cout << '\n';
        }
    }

    return 0;
}
