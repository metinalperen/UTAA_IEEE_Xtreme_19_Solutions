#include <iostream>
#include <cstring>
using namespace std;

const int MAXMASK = (1 << 21);

// Precomputed results for all possible masks
int dp[MAXMASK];
bool precomputed = false;

// Precomputed domino pairs: (node1, node2) for each bit position
pair<int,int> dominoPairs[21];

void initDominoPairs() {
    int id = 0;
    for (int i = 1; i <= 7; i++) {
        for (int j = i + 1; j <= 7; j++) {
            dominoPairs[id++] = {i, j};
        }
    }
}

// Fast validity check with early termination
inline bool isValid(int mask) {
    if (mask == 0) return false;
    
    int degree[8] = {0};
    int parent[8] = {0,1,2,3,4,5,6,7};
    int usedMask = 0;
    
    // Process only set bits
    for (int bit = 0; bit < 21; bit++) {
        if (mask & (1 << bit)) {
            auto [i, j] = dominoPairs[bit];
            degree[i]++;
            degree[j]++;
            usedMask |= (1 << i) | (1 << j);
            
            // Path compression DSU
            int pi = i, pj = j;
            while (parent[pi] != pi) pi = parent[pi];
            while (parent[pj] != pj) pj = parent[pj];
            if (pi != pj) parent[pi] = pj;
        }
    }
    
    // Check connectivity - find first used node's component
    int comp = -1;
    for (int i = 1; i <= 7; i++) {
        if (usedMask & (1 << i)) {
            int p = i;
            while (parent[p] != p) p = parent[p];
            if (comp == -1) comp = p;
            else if (p != comp) return false;
        }
    }
    
    // Count odd degrees
    int oddCnt = 0;
    for (int i = 1; i <= 7; i++) {
        if ((usedMask & (1 << i)) && (degree[i] & 1)) {
            if (++oddCnt > 2) return false; // Early exit
        }
    }
    
    return oddCnt == 0 || oddCnt == 2;
}

// SOS DP: Precompute for all masks using dynamic programming
void precomputeAll() {
    if (precomputed) return;
    precomputed = true;
    
    // First pass: Mark valid single masks
    for (int mask = 1; mask < MAXMASK; mask++) {
        dp[mask] = isValid(mask) ? 1 : 0;
    }
    
    // SOS DP: For each mask, add counts from all submasks
    for (int i = 0; i < 21; i++) {
        for (int mask = 0; mask < MAXMASK; mask++) {
            if (mask & (1 << i)) {
                dp[mask] += dp[mask ^ (1 << i)];
            }
        }
    }
}

// Encode domino ID lookup table
int dominoID[8][8];

void initDominoIDs() {
    int id = 0;
    for (int i = 1; i <= 7; i++) {
        for (int j = i + 1; j <= 7; j++) {
            dominoID[i][j] = id++;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    initDominoPairs();
    initDominoIDs();
    precomputeAll();  // Precompute ALL results once!
    
    int T;
    cin >> T;
    
    while (T--) {
        int M;
        cin >> M;
        
        int mask = 0;
        for (int i = 0; i < M; i++) {
            int x, y;
            cin >> x >> y;
            if (x > y) swap(x, y);
            mask |= (1 << dominoID[x][y]);
        }
        
        cout << dp[mask] << "\n";  // O(1) lookup!
    }
    
    return 0;
}
