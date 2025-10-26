#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU() {}
    DSU(int n): p(n), r(n,0) { iota(p.begin(), p.end(), 0); }
    int find(int x){
        while (p[x] != x){
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    void unite(int a, int b){
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a,b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if(!(cin >> N >> M)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; ++i) cin >> g[i];

    vector<vector<int>> id(N, vector<int>(M, -1));
    vector<int> val; val.reserve((size_t)N*M);
    for (int i = 0; i < N; ++i){
        for (int j = 0; j < M; ++j){
            if (g[i][j] != '.') {
                id[i][j] = (int)val.size();
                val.push_back(g[i][j] - '0');
            }
        }
    }

    int F = (int)val.size();
    DSU dsu(F);

    for (int i = 0; i < N; ++i){
        int j = 0;
        while (j < M){
            if (g[i][j] == '.') { ++j; continue; }
            int l = j;
            while (j < M && g[i][j] != '.') ++j;
            int r = j - 1;
            int L = l, R = r;
            while (L < R){
                dsu.unite(id[i][L], id[i][R]);
                ++L; --R;
            }
        }
    }

    for (int j = 0; j < M; ++j){
        int i = 0;
        while (i < N){
            if (g[i][j] == '.') { ++i; continue; }
            int t = i;
            while (i < N && g[i][j] != '.') ++i;
            int b = i - 1;
            int T = t, B = b;
            while (T < B){
                dsu.unite(id[T][j], id[B][j]);
                ++T; --B;
            }
        }
    }

    vector<array<int,10>> cnt(F);
    for (int i = 0; i < F; ++i) cnt[i].fill(0);
    vector<int> rootOf(F);
    for (int u = 0; u < F; ++u){
        int r = dsu.find(u);
        rootOf[u] = r;
        cnt[r][val[u]]++;
    }


    vector<int> choose(F, 0);
    for (int r = 0; r < F; ++r){
        if (dsu.find(r) != r) continue; // only roots
        long long bestCost = LLONG_MAX;
        int bestD = 0;
        // Evaluate costs for d = 0..9 using the small histogram
        for (int d = 0; d <= 9; ++d){
            long long cost = 0;
            for (int t = 0; t <= 9; ++t){
                if (cnt[r][t]) cost += 1LL * cnt[r][t] * llabs(d - t);
            }
            if (cost < bestCost || (cost == bestCost && d < bestD)){
                bestCost = cost;
                bestD = d;
            }
        }
        choose[r] = bestD;
    }

    for (int i = 0; i < N; ++i){
        for (int j = 0; j < M; ++j){
            if (g[i][j] == '.') {
                cout << '.';
            } else {
                int r = rootOf[id[i][j]];
                cout << char('0' + choose[r]);
            }
        }
        cout << '\n';
    }
    return 0;
}
