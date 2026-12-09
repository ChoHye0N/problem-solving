#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> arr, prefix;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;
    arr.assign(n, 0);
    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }

    prefix.assign(n + 1, 0);
    for (int i = 0; i < n; i++){
        prefix[i + 1] = prefix[i] + arr[i];
    }

    int total = prefix[n], res = 0;

    for (int i = 1; i < n - 1; i++){
        int cur = (total - arr[0] - arr[i]) + (total - prefix[i + 1]);
        res = max(res, cur);
    }

    for (int i = 1; i < n - 1; i++){
        int cur = (total - arr[n - 1] - arr[i]) + prefix[i];
        res = max(res, cur);
    }

    for (int i = 1; i < n - 1; i++){
        int cur = (total - arr[0] - arr[n - 1]) + arr[i];
        res = max(res, cur);
    }

    cout << res;

    return 0;
}