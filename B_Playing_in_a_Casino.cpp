#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<vector<long long>> a(n, vector<long long>(m));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    long long ans = 0;


    for (int j = 0; j < m; j++) {

        vector<long long> col(n);

        for (int i = 0; i < n; i++) {
            col[i] = a[i][j];
        }
        sort(col.begin(), col.end());


        vector<long long> pref(n, 0);


        for (int i = n - 2; i >= 0; i--) {
            pref[i] = pref[i + 1] + col[i + 1];
        }

        for (int i = 0; i < n; i++) {
            long long x = col[i];
            long long cnt = n - i - 1;
            ans += pref[i] - x * cnt;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}