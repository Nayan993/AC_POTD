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

/* ========== TREE ========== */
// Binary Tree Node
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Rooted Tree via adjacency list (1-indexed, undirected edges read as tree)
// Usage: build adj[], then call dfs(root, -1)
vector<int> adj_tree[MAX_N];
int par[MAX_N], depth[MAX_N], subtree_sz[MAX_N];

void dfs_tree(int u, int p, int d = 0) {
    par[u] = p;
    depth[u] = d;
    subtree_sz[u] = 1;
    for (int v : adj_tree[u]) {
        if (v == p) continue;
        dfs_tree(v, u, d + 1);
        subtree_sz[u] += subtree_sz[v];
    }
}

// Read a rooted tree (n nodes, n-1 edges, 1-indexed)
// Call: read_tree(n); dfs_tree(1, -1);
void read_tree(int n) {
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj_tree[u].pb(v);
        adj_tree[v].pb(u);
    }
}

/* ========== GRAPH ========== */
// Adjacency list for weighted/unweighted graphs (1-indexed)
vector<pii> adj_graph[MAX_N]; // {neighbour, weight}
// For unweighted: adj_graph[u].pb({v, 1})

// Read undirected weighted graph
// Call: read_graph(n, m);
void read_graph(int n, int m) {
    for (int i = 0; i < m; i++) {
        int u, v, w; cin >> u >> v >> w;
        adj_graph[u].pb({v, w});
        adj_graph[v].pb({u, w});
    }
}

// BFS (unweighted shortest path)
vi bfs(int src, int n) {
    vi dist(n + 1, -1);
    queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [v, w] : adj_graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

// Dijkstra (weighted shortest path)
vll dijkstra(int src, int n) {
    vll dist(n + 1, LLONG_MAX);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj_graph[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// DSU / Union-Find
struct DSU {
    vi par, rnk;
    DSU(int n) : par(n + 1), rnk(n + 1, 0) { iota(all(par), 0); }
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        par[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
    bool same(int a, int b) { return find(a) == find(b); }
};

/* ---------- Solve ---------- */
// void solve() {
//     int n;
//     cin >> n;
//     string s;
//     cin >> s;
//     unordered_map<int,int> mp1;
//     for(int i = 0; i < s.size(); i++){
//         if(s[i] == '1') mp1[i + 1]++;
//     }
//     ll ans = 0;
//     unordered_map<int,int> mp2;
//     for(int i = 1; i <= n; i++) mp2[i]++;

//     for(int i = 1; i <= n; i++){
//         if(mp1.find(i) == mp1.end()){
//             for(int k = 1; k <= n; k++){
//                 int t = 1;
//                 bool flag = false;
//                 while(k * t <= n){
//                     if(mp2.find(k * t) != mp2.end() && k * t == i){
//                         ans += k;
//                         mp2.erase(k * t);
//                         flag = true;
//                         break;
//                     }
//                     else if(mp2.find(k * t) != mp2.end()){
//                         break;
//                     }
//                     t++;
//                 }
//                 if(flag) break;
//             }
//         }
//     }
//     cout << ans << endl;
// }
void solve() {
    int n;
    cin >> n;

    string s;
    cin >> s;

    unordered_map<int, int> mp1;

    for(int i = 0; i < s.size(); i++){
        if(s[i] == '1')
            mp1[i + 1]++;
    }

    ll ans = 0;

    unordered_set<int> st;

    for(int k = 1; k <= n; k++){
        int t = 1;

        while(k * t <= n){

            int num = k * t;

            // num is present in T, so we cannot go further
            if(mp1.find(num) != mp1.end())
                break;

            // num is still present in S
            if(st.find(num) == st.end()){
                st.insert(num);
                ans += k;
            }

            t++;
        }
    }

    cout << ans << endl;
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