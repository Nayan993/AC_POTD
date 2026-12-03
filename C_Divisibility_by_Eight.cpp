#include <bits/stdc++.h>
using namespace std;

bool isSubsequence(string &s, string &t) {
    int i = 0, j = 0;

    while (i < s.size() && j < t.size()) {
        if (s[i] == t[j]) j++;
        i++;
    }

    return j == t.size();
}

int main() {
    string s;
    cin >> s;

    for (int x = 0; x < 1000; x += 8) {
        string t = to_string(x);

        if (isSubsequence(s, t)) {
            cout << "YES\n";
            cout << t << '\n';
            return 0;
        }
    }

    cout << "NO\n";
}