#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct BIT{
    int n;
    vector<ll> t;

    BIT(int n) : n(n), t(n + 1){}

    void add(int i, ll v){
        for (; i <= n; i += i & -i) t[i] += v;
    }

    ll sum(int i){
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    ll sum(int l, int r){
        return sum(r) - sum(l - 1);
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    BIT bit(n);
    vector<ll> arr(n + 1, 0);

    for (int i = 0; i < m; i++){
        int op, a, b;
        cin >> op >> a >> b;

        if (op == 0){
            if (a > b) swap(a, b);
            cout << bit.sum(a, b) << '\n';
        }
        else{
            bit.add(a, b - arr[a]);
            arr[a] = b;
        }
    }

    return 0;
}