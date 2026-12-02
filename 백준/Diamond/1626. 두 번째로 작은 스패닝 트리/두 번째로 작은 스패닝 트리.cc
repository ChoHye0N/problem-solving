#include <bits/stdc++.h>
using namespace std;

struct Edge{
    int u, v, w;
};

struct DSU{
    vector<int> p, r;

    DSU(int n) : p(n + 1), r(n + 1){
        for (int i = 1; i < n + 1; i++){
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

const int MAX = 50001;
const int LOG = 17;
const int NONE = INT_MIN;

vector<pair<int, int>> adj[MAX];
int parent[LOG][MAX], depth[MAX];
int mx1[LOG][MAX], mx2[LOG][MAX];

void dfs(int curr, int p, int d){
    depth[curr] = d;
    parent[0][curr] = p;

    for (auto [next, w] : adj[curr]){
        if (next != p){
            mx1[0][next] = w;
            dfs(next, curr, d + 1);
        }
    }
}

void update(int& a1, int& a2, int x){
    if (x > a1){
        a2 = a1;
        a1 = x;
    }
    else if (x != a1 && x > a2){
        a2 = x;
    }
}

pair<int, int> query(int u, int v){
    int a1 = NONE, a2 = NONE;

    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];

    for (int i = 0; i < LOG; i++){
        if (diff >> i & 1){
            update(a1, a2, mx1[i][u]);
            update(a1, a2, mx2[i][u]);
            u = parent[i][u];
        }
    }

    if (u == v) return {a1, a2};

    for (int i = LOG - 1; i >= 0; i--){
        if (parent[i][u] != parent[i][v]){
            update(a1, a2, mx1[i][u]);
            update(a1, a2, mx2[i][u]);
            update(a1, a2, mx1[i][v]);
            update(a1, a2, mx2[i][v]);
            u = parent[i][u];
            v = parent[i][v];
        }
    }

    update(a1, a2, mx1[0][u]);
    update(a1, a2, mx1[0][v]);

    return {a1, a2};
}

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++){
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = {u, v, w};
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b){
        return a.w < b.w;
    });

    DSU dsu(n);
    vector<bool> used(m, false);
    int mst = 0, cnt = 0;

    for (int i = 0; i < m; i++){
        Edge& e = edges[i];
        if (dsu.unite(e.u, e.v)){
            adj[e.u].push_back({e.v, e.w});
            adj[e.v].push_back({e.u, e.w});
            used[i] = true;
            mst += e.w;
            cnt++;
        }
    }

    if (cnt != n - 1){
        cout << -1;
        return 0;
    }

    for (int i = 0; i < LOG; i++){
        for (int j = 0; j < n + 1; j++){
            mx1[i][j] = mx2[i][j] = NONE;
        }
    }

    dfs(1, 0, 0);

    for (int i = 1; i < LOG; i++){
        for (int j = 1; j < n + 1; j++){
            int mid = parent[i - 1][j];
            parent[i][j] = parent[i - 1][mid];

            mx1[i][j] = mx1[i - 1][j];
            mx2[i][j] = mx2[i - 1][j];
            update(mx1[i][j], mx2[i][j], mx1[i - 1][mid]);
            update(mx1[i][j], mx2[i][j], mx2[i - 1][mid]);
        }
    }

    int best = INT_MAX;
    for (int i = 0; i < m; i++){
        if (used[i]) continue;

        Edge& e = edges[i];
        if (e.u == e.v) continue;

        auto [a1, a2] = query(e.u, e.v);
        int cand = (a1 < e.w) ? a1 : a2;
        if (cand == NONE) continue;

        best = min(best, e.w - cand);
    }

    cout << (best == INT_MAX ? -1 : mst + best);

    return 0;
}