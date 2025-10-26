// Visit Egypt - order matters compositions
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; 
    if (!(cin >> T)) return 0;

    struct Q { int N; int M; int A; };
    vector<Q> qs(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        int N, M, A; 
        cin >> N >> M >> A;
        qs[i] = {N, M, A};
        if (N > maxN) maxN = N;
    }

    // Denominations scaled by 25 piastres
    const int d[9] = {1,2,4,20,40,80,200,400,800};

    const int maxS = 212 * maxN;                 // up to 21,200,000
    vector<int> dp(maxS + 1, 0);
    dp[0] = 1;

    for (int s = 1; s <= maxS; ++s) {
        long long acc = 0;
        if (s >= 1)   acc += dp[s-1];
        if (s >= 2)   acc += dp[s-2];
        if (s >= 4)   acc += dp[s-4];
        if (s >= 20)  acc += dp[s-20];
        if (s >= 40)  acc += dp[s-40];
        if (s >= 80)  acc += dp[s-80];
        if (s >= 200) acc += dp[s-200];
        if (s >= 400) acc += dp[s-400];
        if (s >= 800) acc += dp[s-800];
        dp[s] = int(acc % MOD);
    }

    ostringstream out;
    for (const auto &q : qs) {
        int s = 212 * q.N;
        int ans = dp[s];

        long long diffM = llabs((long long)q.M - ans);
        long long diffA = llabs((long long)q.A - ans);

        if (q.M == ans && q.A == ans) {
            out << "TIE\n";
        } else if (diffM < diffA) {
            out << "Mikel\n";
        } else if (diffA < diffM) {
            out << "Andrew\n";
        } else {
            out << "NONE\n";
        }
    }

    cout << out.str();
    return 0;
}
