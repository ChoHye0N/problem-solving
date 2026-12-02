#include <bits/stdc++.h>
using namespace std;

struct Edge{
    int u, v, w;
};

struct DSU{
    vector<int> p, r;

    DSU(int n) : p(n), r(n){
        for (int i = 0; i < n; i++){
            p[i] = i;
        }
    }

    int find(int x){
        if (p[x] == x) return x;
        return p[x] = find(p[x]);
    }

    bool unite(int a, int b){
        a = find(a), b = find(b);

        if (a == b) return false;

        if (r[a] < r[b]) swap(a, b);

        p[b] = a;
        if (r[a] == r[b]) r[a]++;

        return true;
    }
};

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<Edge> edges;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            int w;
            cin >> w;

            if (i == j || j < i) continue;
            edges.push_back({i, j, w});
        }
    }

    sort(edges.begin(), edges.end(), [](auto& a, auto& b){
        return a.w < b.w;
    });

    DSU dsu(n);
    long long sum = 0;

    for (auto& e : edges){
        if (dsu.unite(e.u, e.v)){
            sum += e.w;
        }
    }

    cout << sum;

    return 0;
}