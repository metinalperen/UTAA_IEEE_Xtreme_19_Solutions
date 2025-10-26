#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N, K;
        string S;
        cin >> N >> K >> S;

        vector<int> flipped(N + 1, 0);
        int currFlip = 0;
        int ans = 0;
        bool impossible = false;

        for (int i = 0; i < N; ++i) {
            currFlip ^= flipped[i];  // update current parity of flips

            bool isSad = ((S[i] == 'S') ^ currFlip); // true if effective state is sad
            if (isSad) {
                if (i + K > N) { // can't flip out of range
                    impossible = true;
                    break;
                }
                ans++;
                currFlip ^= 1;          // start new flip window
                flipped[i + K] ^= 1;    // flip effect ends at i + K
            }
        }

        cout << (impossible ? -1 : ans) << '\n';
    }

    return 0;
}