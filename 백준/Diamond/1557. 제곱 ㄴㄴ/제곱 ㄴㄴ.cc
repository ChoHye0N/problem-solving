#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<ll> primes;

ll dfs(ll n, int idx, ll d, int sign){
    ll res = 0;

    for (int i = idx; i < primes.size(); i++){
        ll nd = d * primes[i];
        if (nd * nd > n) break;

        res += -sign * (n / (nd * nd));
        res += dfs(n, i + 1, nd, -sign);
    }

    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    ll k;
    cin >> k;

    ll s = 1, e = 2 * k + 10;

    int lim = sqrtl(e) + 2;
    vector<bool> comp(lim + 1, false);

    for (int i = 2; i <= lim; i++){
        if (comp[i]) continue;

        primes.push_back(i);
        for (ll j = (ll)i * i; j <= lim; j += i){
            comp[j] = true;
        }
    }

    while (s < e){
        ll mid = s + (e - s) / 2;

        if ((mid + dfs(mid, 0, 1, 1)) >= k) e = mid;
        else s = mid + 1;
    }

    cout << s;

    return 0;
}