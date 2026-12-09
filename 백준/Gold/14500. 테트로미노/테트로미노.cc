#include <bits/stdc++.h>
using namespace std;
using Point = pair<int, int>;
using Shape = vector<Point>;

int n, m, res;
vector<vector<int>> board;
vector<Shape> temp = {
    {{0, 0}, {1, 0}, {2, 0}, {3, 0}}, // ㅡ 모양
    {{0, 0}, {1, 0}, {0, 1}, {1, 1}}, // ㅁ 모양
    {{0, 0}, {0, 1}, {0, 2}, {1, 2}}, // ㄴ 모양
    {{0, 0}, {0, 1}, {1, 1}, {1, 2}}, // ㄹ 모양
    {{0, 0}, {1, 0}, {2, 0}, {1, 1}}  // ㅜ 모양
};

Shape rotate(Shape& shape){
    Shape next;
    for (auto [x, y] : shape){
        next.push_back({-y, x});
    }
    return next;
}

Shape reflect(Shape& shape){
    Shape next;
    for (auto [x, y] : shape){
        next.push_back({-x, y});
    }
    return next;
}

void check(int x, int y, Shape& shape){
    int sum = 0;

    for (auto [dx, dy] : shape){
        int nx = x + dx, ny = y + dy;
        if (nx < 0 || nx >= m || ny < 0 || ny >= n) return;
        sum += board[ny][nx];
    }

    res = max(res, sum);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    res = 0;
    board.assign(n, vector<int>(m));
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            cin >> board[i][j];
        }
    }

    for (auto shape : temp){
        for (int i = 0; i < 2; i++){
            for (int j = 0; j < 4; j++){
                for (int y = 0; y < n; y++){
                    for (int x = 0; x < m; x++){
                        check(x, y, shape);
                    }
                }
                shape = rotate(shape);
            }
            shape = reflect(shape);
        }
    }

    cout << res;

    return 0;
}