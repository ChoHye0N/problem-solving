#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> arr, res;

void dfs(int s, int d){
    if (d == m) {
        for (int i = 0; i < m; i++){
            cout << res[i] << ' ';
        }
        cout << '\n';

        return;
    }
    for (int i = s; i < n; i++){
        res[d] = arr[i];
        dfs(i + 1, d + 1);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    arr.assign(n, 0);
    res.assign(m, 0);

    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }
    sort(arr.begin(), arr.end());

    dfs(0, 0);

    return 0;
}