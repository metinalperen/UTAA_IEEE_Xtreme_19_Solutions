#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSIZE];
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template<typename T>
    bool nextInt(T &out) {
        char c = getChar();
        if (!c) return false;
        while (c!='-' && (c<'0' || c>'9')) {
            c = getChar();
            if (!c) return false;
        }
        T sign = 1;
        if (c == '-') { sign = -1; c = getChar(); }
        long long val = 0;
        for (; c >= '0' && c <= '9'; c = getChar()) val = val * 10 + (c - '0');
        out = (T)(val * sign);
        return true;
    }
} in;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, k;
    if (!in.nextInt(N)) return 0;
    in.nextInt(k);

    vector<int> cost(N, 0); // cost[0]=0
    static bool present[1001] = {false};
    for (int i = 1; i <= N - 1; ++i) {
        int c; in.nextInt(c);
        cost[i] = c;
        present[c] = true;
    }

    int K = k / 2; // dp üst sınır
    vector<char> dp(K + 1, 0);
    dp[0] = 1;
    for (int c = 1; c <= 1000; ++c) if (present[c]) {
        for (int x = c; x <= K; ++x) {
            if (dp[x - c]) dp[x] = 1;
        }
    }

    int Q; in.nextInt(Q);
    string out; out.reserve((size_t)Q * 4);

    for (int qi = 0; qi < Q; ++qi) {
        int A, B; in.nextInt(A); in.nextInt(B);
        int base = 0;
        if (A != 0) base += cost[A];
        if (B != 0) base += cost[B];

        int rem = k - base;
        if (rem < 0 || (rem & 1)) {
            out += "No\n";
            continue;
        }
        int half = rem >> 1;
        if (half <= K && dp[half]) out += "Yes\n";
        else out += "No\n";
    }

    cout << out;
    return 0;
}
