#include <bits/stdc++.h>
using namespace std;

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    const int MAX = 123456;
    vector<bool> eratos(MAX * 2 + 1, true);
    vector<int> dp(MAX * 2 + 1, 0);
    eratos[0] = eratos[1] = false;

    for (int i = 2; i * i <= MAX * 2; i++){
        if (!eratos[i]) continue;

        for (int j = i * i; j <= MAX * 2; j += i){
            eratos[j] = false;
        }
    }

    int cnt = 0;
    for (int i = 1; i <= MAX * 2; i++){
        if (eratos[i]) cnt++;
        dp[i] = cnt;
    }

    while (true){
        int n;
        cin >> n;

        if (n == 0) break;

        cout << dp[n * 2] - dp[n] << '\n';
    }

    return 0;
}