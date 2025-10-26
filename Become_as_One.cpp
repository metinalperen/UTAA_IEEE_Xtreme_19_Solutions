#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<long long> prefix(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        int a;
        cin >> a;
        prefix[i] = prefix[i - 1] + (1LL << a);
    }
    while (Q--) {
        int L, R;
        cin >> L >> R;
        long long total = prefix[R] - prefix[L - 1];
        bool ok = total > 0 && (total & (total - 1)) == 0;
        cout << (ok ? "Yes" : "No") << '\n';
    }
    return 0;
}