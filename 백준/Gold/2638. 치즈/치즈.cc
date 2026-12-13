#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> arr;

struct Point{
    int x, y;
};

void bfs(){
    queue<Point> q;
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    vector<vector<int>> cnts(n, vector<int>(m, 0));

    visited[0][0] = true;
    q.push({0, 0});

    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    while (!q.empty()){
        Point curr = q.front();
        q.pop();

        for (int i = 0; i < 4; i++){
            int nx = curr.x + dx[i], ny = curr.y + dy[i];

            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (visited[ny][nx]) continue;
            if (arr[ny][nx] == 1){
                cnts[ny][nx]++;
                continue;
            }

            q.push({nx, ny});
            visited[ny][nx] = true;
        }
    }

    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            if (cnts[i][j] >= 2) arr[i][j] = 0;
        }
    }
}

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    arr.assign(n, vector<int>(m));
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            cin >> arr[i][j];
        }
    }

    int res = 0;
    while (true){
        bool isok = true;
        
        bfs();
        res++;

        for (int i = 0; i < n; i++){
            for (int j = 0; j < m; j++){
                if (arr[i][j] == 1){
                    isok = false;
                    break;
                }
            }
            if (!isok) break;
        }

        if (isok) break;
    }

    cout << res;

    return 0;
}