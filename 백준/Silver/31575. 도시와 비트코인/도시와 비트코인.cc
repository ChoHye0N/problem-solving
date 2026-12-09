#include <bits/stdc++.h>
using namespace std;

int n, m;
int dx[] = {0, 1}, dy[] = {1, 0};
vector<vector<int>> arr;

struct Point{
    int x, y;
};

void bfs(vector<vector<bool>>& visited){
    queue<Point> q;
    q.push({0, 0});
    visited[0][0] = true;

    while (!q.empty()){
        Point curr = q.front();
        q.pop();

        for (int i = 0; i < 2; i++){
            int nx = curr.x + dx[i], ny = curr.y + dy[i];

            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (visited[ny][nx] || arr[ny][nx] == 0) continue;

            q.push({nx, ny});
            visited[ny][nx] = true;
        }
        
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> m >> n;
    arr.assign(n, vector<int>(m));
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            cin >> arr[i][j];
        }
    }

    vector<vector<bool>> visited(n, vector<bool>(m, false));
    bfs(visited);

    cout << (visited[n - 1][m - 1] ? "Yes" : "No");

    return 0;
}