#include <bits/stdc++.h>
using namespace std;

int n, maxN, res;
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
vector<vector<int>> arr;

struct Point{
    int x, y;
};

void bfs(vector<vector<bool>>& visited, int x, int y, int h){
    queue<Point> q;
    q.push({x, y});
    visited[y][x] = true;

    while (!q.empty()){
        Point curr = q.front();
        q.pop();

        for (int i = 0; i < 4; i++){
            int nx = curr.x + dx[i], ny = curr.y + dy[i];

            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            if (visited[ny][nx] || arr[ny][nx] <= h) continue;

            q.push({nx, ny});
            visited[ny][nx] = true;
        }
    }
}

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;
    maxN = 0, res = 0;
    arr.assign(n, vector<int>(n));
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            cin >> arr[i][j];
            maxN = max(maxN, arr[i][j]);
        }
    }

    res = 0;
    for (int h = 0; h < maxN; h++){
        int area = 0;
        vector<vector<bool>> visited(n, vector<bool>(n, false));

        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                if (visited[i][j] || arr[i][j] <= h) continue;
                bfs(visited, j, i, h);
                area++;
            }
        }
        res = max(res, area);
    }

    cout << res;

    return 0;
}