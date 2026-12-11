#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;

    // suf[i] = gcd(a[i], a[i+1], ..., a[n-1]);  suf[n] = 0
    vector<ll> suf(n + 1, 0);
    for (int i = n - 1; i >= 0; i--)
        suf[i] = gcd(suf[i + 1], a[i]);

    ll ans = 0;
    for (int i = 0; i + 1 < n; i++) {
        // G_i = lcm(a[i], baad wale sab ka gcd)
        ll G = a[i] / gcd(a[i], suf[i + 1]) * suf[i + 1];
        ans = gcd(ans, G);
    }

    cout << ans << "\n";
    return 0;
}