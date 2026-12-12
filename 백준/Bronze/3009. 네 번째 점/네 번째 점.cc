#include <bits/stdc++.h>
using namespace std;

int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    map<int, int> xx, yy;
    for (int i = 0; i < 3; i++){
        int x, y;
        cin >> x >> y;
        xx[x]++, yy[y]++;
    }

    int res[] = {0, 0};
    for (auto x : xx){
        if (x.second == 1) res[0] = x.first;
    }
    for (auto y : yy){
        if (y.second == 1) res[1] = y.first;
    }

    cout << res[0] << ' ' << res[1];

    return 0;
}