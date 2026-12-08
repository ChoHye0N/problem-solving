#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        int a[32];
        char s[8];
        for (int i = 0; i < n; i++) {
            cin >> s;
            if (i < 32) {
                a[i] = (s[0] == 'E') << 3 | (s[1] == 'S') << 2
                    | (s[2] == 'T') << 1 | (s[3] == 'J');
            }
        }

        if (n > 32) {
            cout << "0\n";
            continue;
        }

        int res = INT_MAX;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int dij = __builtin_popcount(a[i] ^ a[j]);
                for (int k = j + 1; k < n; k++) {
                    int d = dij + __builtin_popcount(a[j] ^ a[k])
                        + __builtin_popcount(a[k] ^ a[i]);
                    if (d < res) res = d;
                }
            }

        cout << res << '\n';
    }
    return 0;
}