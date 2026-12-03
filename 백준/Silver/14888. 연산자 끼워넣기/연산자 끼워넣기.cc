#include <bits/stdc++.h>
using namespace std;

int n;
int maxN, minN;
vector<int> nums, ops;
// operator: +, -, x, /

int calc(int curr, int op, int idx){
    if (op == 0) curr += nums[idx + 1];
    else if (op == 1) curr -= nums[idx + 1];
    else if (op == 2) curr *= nums[idx + 1];
    else curr /= nums[idx + 1];

    return curr;
}

void dfs(int curr, int d){
    if (d == n - 1){
        maxN = max(maxN, curr);
        minN = min(minN, curr);

        return;
    }

    for (int i = 0; i < 4; i++){
        if (ops[i] == 0) continue;

        int next = calc(curr, i, d);

        ops[i]--;
        dfs(next, d + 1);
        ops[i]++;
    }
}

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;
    maxN = INT_MIN, minN = INT_MAX;
    nums.assign(n, 0);
    ops.assign(4, 0);

    for (int i = 0; i < n; i++){
        cin >> nums[i];
    }
    for (int i = 0; i < 4; i++){
        cin >> ops[i];
    }

    dfs(nums[0], 0);

    cout << maxN << '\n' << minN;

    return 0;
}