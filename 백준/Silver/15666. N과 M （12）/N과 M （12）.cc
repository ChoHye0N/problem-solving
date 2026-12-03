#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> nums, seq;

void dfs(int s, int d){
    if (d == m){
        for (int i = 0; i < m; i++){
            cout << seq[i] << ' ';
        }
        cout << '\n';

        return;
    }

    for (int i = s; i < n; i++){
        seq[d] = nums[i];
        dfs(i, d + 1);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    nums.assign(n, 0);
    for (int i = 0; i < n; i++){
        cin >> nums[i];
    }

    sort(nums.begin(), nums.end());
    nums.erase(unique(nums.begin(), nums.end()), nums.end());
    n = nums.size();
    seq.assign(m, 0);

    dfs(0, 0);

    return 0;
}