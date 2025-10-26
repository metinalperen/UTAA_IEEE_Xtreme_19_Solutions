#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>

using namespace std;

const int MAXN = 1000001;
const int LOGN = 21; // 2^20 > 10^6
const int INF = 1e9;

vector<int> adj[MAXN];
int color[MAXN];
int dist_to_white[MAXN]; // Adım 1: D[i] dizisi

// Adım 2: Binary Lifting için tablolar
int depth[MAXN];
int parent[MAXN];
int up[MAXN][LOGN];
int min_path[MAXN][LOGN];

// Multi-Source BFS (Adım 1)
void bfs_distances(int n) {
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (color[i] == 1) {
            dist_to_white[i] = 0;
            q.push(i);
        } else {
            dist_to_white[i] = INF;
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (dist_to_white[v] == INF) {
                dist_to_white[v] = dist_to_white[u] + 1;
                q.push(v);
            }
        }
    }
}

// Binary Lifting için DFS (Adım 2a)
void dfs(int u, int p, int d) {
    depth[u] = d;
    parent[u] = p;
    up[u][0] = p;
    min_path[u][0] = dist_to_white[u]; // Temel durum k=0

    for (int k = 1; k < LOGN; ++k) {
        up[u][k] = up[up[u][k - 1]][k - 1];
        min_path[u][k] = min(min_path[u][k - 1], min_path[up[u][k - 1]][k - 1]);
    }

    for (int v : adj[u]) {
        if (v != p) {
            dfs(v, u, d + 1);
        }
    }
}

// LCA Bulma (Adım 2b)
int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);

    for (int k = LOGN - 1; k >= 0; --k) {
        if (depth[u] - (1 << k) >= depth[v]) {
            u = up[u][k];
        }
    }

    if (u == v) return u;

    for (int k = LOGN - 1; k >= 0; --k) {
        if (up[u][k] != up[v][k]) {
            u = up[u][k];
            v = up[v][k];
        }
    }
    return up[u][0];
}

// Yoldaki minimumu bulma (Adım 2b)
int query_path_up(int u, int target_depth) {
    int min_val = INF;
    for (int k = LOGN - 1; k >= 0; --k) {
        // Ata, hedef derinlikte veya daha derindeyse atla
        if (depth[up[u][k]] >= target_depth) {
            min_val = min(min_val, min_path[u][k]);
            u = up[u][k];
        }
    }
    // Döngü bittiğinde 'u' ya hedeftedir ya da hedefin hemen altındadır.
    // Son olarak 'u'nun kendisini de (hedefe ulaşan son parça) ekle
    min_val = min(min_val, dist_to_white[u]); 
    return min_val;
}


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    for (int i = 1; i <= n; ++i) {
        cin >> color[i];
    }

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // --- Adım 1: Ön İşlem (Mesafeler) ---
    bfs_distances(n);

    // --- Adım 2a: Ön İşlem (Binary Lifting) ---

    // DÜZELTME 1: Sanal kök (düğüm 0) için değerleri başlat
    depth[0] = 0; // Kök (1) derinlik 1 olacak, sanal kök (0) derinlik 0
    for(int k = 0; k < LOGN; ++k) {
        up[0][k] = 0;
        min_path[0][k] = INF; // Sanal yolların minimumu sonsuzdur
    }
    
    // DÜZELTME 2: DFS'i kök derinliği 1 olacak şekilde başlat
    dfs(1, 0, 1);

    // --- Adım 3: Sorguları Cevaplama ---
    for (int i = 0; i < q; ++i) {
        int u, v;
        cin >> u >> v;

        int l = lca(u, v);
        
        // u -> lca yolundaki min D değerini bul
        int min_u_to_l = query_path_up(u, depth[l]);
        // v -> lca yolundaki min D değerini bul
        int min_v_to_l = query_path_up(v, depth[l]);

        // İki yolun minimumu, tüm u -> v yolunun minimumudur
        cout << min(min_u_to_l, min_v_to_l) << "\n";
    }

    return 0;
}