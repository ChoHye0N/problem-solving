#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    int a, b, c;
    cin >> a >> b >> c;

    int mx0 = a, mx1 = b, mx2 = c;
    int mn0 = a, mn1 = b, mn2 = c;

    for (int i = 1; i < n; i++){
        cin >> a >> b >> c;

        // max
        int nmx0 = max(mx0, mx1) + a;
        int nmx1 = max({mx0, mx1, mx2}) + b;
        int nmx2 = max(mx1, mx2) + c;
        mx0 = nmx0; mx1 = nmx1; mx2 = nmx2;

        // min
        int nmn0 = min(mn0, mn1) + a;
        int nmn1 = min({mn0, mn1, mn2}) + b;
        int nmn2 = min(mn1, mn2) + c;
        mn0 = nmn0; mn1 = nmn1; mn2 = nmn2;
    }

    cout << max({mx0, mx1, mx2}) << ' ' << min({mn0, mn1, mn2});

    return 0;
}