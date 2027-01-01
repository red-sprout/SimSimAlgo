#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

string s;
ll b;

int main() {
    FASTIO;
    cin >> s >> b;
    int sz = s.length();
    ll res = 0, t = 1;
    for (int i = sz - 1; i >= 0; --i) {
        int num = 0;
        if ('0' <= s[i] && s[i] <= '9') {
            num = s[i] - '0';
        } else {
            num = s[i] - 'A' + 10;
        }
        res += num * t;
        t *= b;
    }
    cout << res << endl;
    return 0;
}