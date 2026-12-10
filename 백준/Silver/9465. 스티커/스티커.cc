#include <bits/stdc++.h>
using namespace std;

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--){
        int n;
        cin >> n;
        vector<vector<int>> arr(2, vector<int>(n));
        for (int i = 0; i < 2; i++){
            for (int j = 0; j < n; j++){
                cin >> arr[i][j];
            }
        }

        vector<vector<int>> dp(2, vector<int>(n + 1, 0));
        dp[0][1] = arr[0][0], dp[1][1] = arr[1][0];

        for (int i = 2; i <= n; i++){
            dp[0][i] = arr[0][i - 1] + max(dp[1][i - 1], dp[1][i - 2]);
            dp[1][i] = arr[1][i - 1] + max(dp[0][i - 1], dp[0][i - 2]);
        }

        cout << max(dp[0][n], dp[1][n]) << '\n';
    }

    return 0;
}