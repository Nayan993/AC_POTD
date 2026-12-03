#include <bits/stdc++.h>
using namespace std;

int m, s;
int dp[101][901];

// Can we make sum using remaining positions?
bool can(int pos, int sum) {

    // All positions used
    if (pos == m)
        return sum == 0;

    // Invalid sum
    if (sum < 0)
        return false;

    // Maximum possible sum with remaining digits
    if (sum > 9 * (m - pos))
        return false;

    if (dp[pos][sum] != -1)
        return dp[pos][sum];

    int start = (pos == 0 ? 1 : 0);

    for (int digit = start; digit <= 9; digit++) {

        if (can(pos + 1, sum - digit))
            return dp[pos][sum] = 1;
    }

    return dp[pos][sum] = 0;
}


// Construct minimum number
string getMin() {

    string ans;
    int sum = s;

    for (int pos = 0; pos < m; pos++) {

        int start = (pos == 0 ? 1 : 0);

        for (int digit = start; digit <= 9; digit++) {

            if (can(pos + 1, sum - digit)) {

                ans += char('0' + digit);
                sum -= digit;

                break;
            }
        }
    }

    return ans;
}


// Construct maximum number
string getMax() {

    string ans;
    int sum = s;

    for (int pos = 0; pos < m; pos++) {

        int start = (pos == 0 ? 1 : 0);

        for (int digit = 9; digit >= start; digit--) {

            if (can(pos + 1, sum - digit)) {

                ans += char('0' + digit);
                sum -= digit;

                break;
            }
        }
    }

    return ans;
}


void solve() {

    cin >> m >> s;

    // Special case: m = 1, s = 0
    // Number 0 has length 1 and digit sum 0.
    
    if (m == 1 && s == 0) {
        cout << "0 0\n";
        return;
    }

    // Impossible
    if (s == 0 || s > 9 * m) {
        cout << "-1 -1\n";
        return;
    }

    memset(dp, -1, sizeof(dp));

    if (!can(0, s)) {
        cout << "-1 -1\n";
        return;
    }

    cout << getMin() << " " << getMax() << '\n';
}


int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}