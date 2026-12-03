#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll dp[100005][2];

ll func(int i, int flag, int n, int k,
        vector<ll> &a, vector<int> &t, vector<ll> &pref) {

    if (i >= n)
        return 0;

    if (dp[i][flag] != -1)
        return dp[i][flag];

    ll notPick = (t[i] ? a[i] : 0)
               + func(i + 1, flag, n, k, a, t, pref);

    ll pick = 0;

    if (flag && i + k <= n) {

        // Sum of a[i ... i+k-1]
        ll sum = pref[i + k] - pref[i];

        pick = sum + func(i + k, 0, n, k, a, t, pref);
    }

    return dp[i][flag] = max(pick, notPick);
}

void solve() {

    int n, k;
    cin >> n >> k;

    vector<ll> a(n);
    vector<int> t(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    for (int i = 0; i < n; i++)
        cin >> t[i];

    vector<ll> pref(n + 1, 0);

    for (int i = 0; i < n; i++)
        pref[i + 1] = pref[i] + a[i];

    memset(dp, -1, sizeof(dp));

    cout << func(0, 1, n, k, a, t, pref) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
}