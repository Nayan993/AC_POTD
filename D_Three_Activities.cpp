#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<pair<long long, int>> a(n), b(n), c(n);
    
    for (int i = 0; i < n; i++) {
        long long val;
        cin >> val;
        a[i] = {val, i};
    }
    for (int i = 0; i < n; i++) {
        long long val;
        cin >> val;
        b[i] = {val, i};
    }
    for (int i = 0; i < n; i++) {
        long long val;
        cin >> val;
        c[i] = {val, i};
    }
    sort(a.rbegin(), a.rend());
    sort(b.rbegin(), b.rend());
    sort(c.rbegin(), c.rend());

    long long maxi = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                if (a[i].second != b[j].second && 
                    a[i].second != c[k].second && 
                    b[j].second != c[k].second) {
                    maxi = max(maxi, a[i].first + b[j].first + c[k].first);
                }
            }
        }
    }

    cout << maxi << endl;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}