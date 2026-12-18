#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<int> roads(n - 1), costs(n);

    for (int i = 0; i < n - 1; i++){
        cin >> roads[i];
    }
    for (int i = 0; i < n; i++){
        cin >> costs[i];
    }

    ll sum = 0, minC = costs[0];
    for (int i = 1; i < n; i++){
        sum += roads[i - 1] * minC;
        if (costs[i] < minC) minC = costs[i];
    }

    cout << sum;

    return 0;
}