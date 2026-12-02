#include <bits/stdc++.h>
using namespace std;

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    cin >> n >> k;

    vector<int> arr(n), prefix(n + 1, 0);
    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }

    for (int i = 0; i < n; i++){
        prefix[i + 1] = prefix[i] + arr[i];
    }

    int res = INT_MIN;
    for (int i = 0; i < n - k + 1; i++){
        res = max(res, prefix[i + k] - prefix[i]);
    }

    cout << res;

    return 0;
}