#include <bits/stdc++.h>
using namespace std;

const int MAX = 200001;
int n, k;
vector<int> dist, ways;

void bfs(){
    queue<int> q;
    dist[n] = 0;
    ways[n] = 1;
    q.push(n);

    while (!q.empty()){
        int curr = q.front();
        q.pop();

        if (curr == k) continue;

        int next[3] = {curr * 2, curr + 1, curr - 1};
        for (int nx : next){
            if (nx < 0 || nx >= MAX) continue;

            if (dist[nx] == -1){
                dist[nx] = dist[curr] + 1;
                ways[nx] = ways[curr];
                q.push(nx);
            }
            else if (dist[nx] == dist[curr] + 1){
                ways[nx] += ways[curr];
            }
        }
    }
}

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> k;
    dist.assign(MAX, -1);
    ways.assign(MAX, 0);

    bfs();

    cout << dist[k] << '\n' << ways[k];
    
    return 0;
}