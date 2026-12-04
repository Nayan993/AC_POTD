/**
 *  ███╗   ██╗ █████╗ ██╗   ██╗ █████╗ ███╗   ██╗
 *  ████╗  ██║██╔══██╗╚██╗ ██╔╝██╔══██╗████╗  ██║
 *  ██╔██╗ ██║███████║ ╚████╔╝ ███████║██╔██╗ ██║
 *  ██║╚██╗██║██╔══██║  ╚██╔╝  ██╔══██║██║╚██╗██║
 *  ██║ ╚████║██║  ██║   ██║   ██║  ██║██║ ╚████║
 *  ╚═╝  ╚═══╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝
 *
 *                    N A Y A N
 *            NIT Allahabad | MNNIT
 *
 */

#include <bits/stdc++.h>
using namespace std;

/* ---------- Macros ---------- */
#define sza(x) ((int)(x).size())
#define all(a) (a).begin(), (a).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define mp make_pair
#define f first
#define s second
#define gcd(a, b) __gcd(a, b)

/* ---------- Types ---------- */
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using vc = vector<char>;
using umii = unordered_map<int, int>;
using umci = unordered_map<char, int>;
using umsi = unordered_map<string, int>;
using si = set<int>;
using sc = set<char>;

/* ---------- Constants ---------- */
const int MAX_N = 1e5 + 5;
const ll MOD = 1e9 + 7;
const ll INF = 1e9;
const ld EPS = 1e-9;

/* ---------- Math Utilities ---------- */
ll lcm(ll a, ll b) { return (a / gcd(a, b)) * b; }

ll mod_add(ll a, ll b, ll m = MOD) { return (a % m + b % m) % m; }
ll mod_sub(ll a, ll b, ll m = MOD) { return ((a % m - b % m) + m) % m; }
ll mod_mul(ll a, ll b, ll m = MOD) { return (a % m * b % m) % m; }

ll mod_exp(ll a, ll b, ll m = MOD) {
    ll res = 1;
    while (b > 0) {
        if (b & 1) res = mod_mul(res, a, m);
        a = mod_mul(a, a, m);
        b >>= 1;
    }
    return res;
}

ll binpow(ll b, ll n) {
    ll result = 1;
    while (n > 0) {
        if (n & 1) result *= b;
        b *= b;
        n >>= 1;
    }
    return result;
}

bool prime(ll a) {
    if (a <= 1) return false;
    for (ll i = 2; i * i <= a; ++i)
        if (a % i == 0) return false;
    return true;
}

/* ---------- Output Helpers ---------- */
inline void yes() { cout << "YES\n"; }
inline void no()  { cout << "NO\n"; }

/* ---------- IO Helpers ---------- */
template <typename T>
void read(vector<T>& v) { for (auto& x : v) cin >> x; }

template <typename T>
void print(const vector<T>& v) { for (const auto& x : v) cout << x << ' '; cout << '\n'; }

/* ---------- Solve ---------- */
void solve() {
    // ll n, m, x, y;
    // cin >> n >> m >> x >> y;
    // vll a(x), b(y);
    // read(a);
    // read(b);
    // vll vec;
    // int i = 0, j = 0;
    // while(i < x && j < y){
    //     if(a[i] < b[j]){
    //         vec.pb(a[i]);
    //         i++;
    //     }
    //     else if(a[i] > b[j]){
    //         vec.pb(b[j]);
    //         j++;
    //     }
    //     else{
    //         vec.pb(a[i]);
    //         i++;
    //         j++;
    //     }
    // }
    // while(i < x){
    //     vec.pb(a[i]);
    //     i++;
    // }
    // while(j < y){
    //     vec.pb(b[j]);
    //     j++;
    // }
    // sort(vec.begin(), vec.end());
    // ll ans = 0;
    // int k = vec.size() - 1;
    // int counter = n + m - 1;
    // while(counter--){
    //     ans += vec[k--];
    // }
    // cout << ans << "\n";
    ll n, m, k, l;
    cin >> n >> m >> k >> l;

    set<ll> s1, s2;

    for(ll i = 0; i < k; i++) {
        ll x;
        cin >> x;
        s1.insert(x);
    }

    for(ll i = 0; i < l; i++) {
        ll x;
        cin >> x;
        s2.insert(x);
    }

    set<ll> all = s1;
    all.insert(s2.begin(), s2.end());

    ll maxi1 = 0, maxi2 = 0;
    ll c1 = 0, c2 = 0, used1 = 0;

    for(auto it = all.rbegin(); it != all.rend(); it++) {
        ll x = *it;

        if(used1 == n + m - 1) break;

        if(s1.count(x) && s2.count(x)) {
            maxi1 += x;
            used1++;
        }
        else if(s1.count(x) && c1 < n) {
            maxi1 += x;
            c1++;
            used1++;
        }
        else if(s2.count(x) && c2 < m - 1) {
            maxi1 += x;
            c2++;
            used1++;
        }
    }

    ll c3 = 0, c4 = 0, used2 = 0;

    for(auto it = all.rbegin(); it != all.rend(); it++) {
        ll x = *it;

        if(used2 == n + m - 1) break;

        if(s1.count(x) && s2.count(x)) {
            maxi2 += x;
            used2++;
        }
        else if(s1.count(x) && c3 < n - 1) {
            maxi2 += x;
            c3++;
            used2++;
        }
        else if(s2.count(x) && c4 < m) {
            maxi2 += x;
            c4++;
            used2++;
        }
    }

    cout << max(maxi1, maxi2) << "\n";


}

/* ---------- Main ---------- */
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}