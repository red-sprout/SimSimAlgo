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

int main() {
    FASTIO;
    string s;
    cin >> s;
    int buf = 0, cnt_b = 0, sz = s.length();
    for (int i = 0; i < sz; ++i) {
        if (s[i] == 'b') ++cnt_b;
    }
    for (int i = 0; i < cnt_b; ++i) {
        if (s[i] == 'b') ++buf;
    }
    int cnt = buf;
    for (int i = cnt_b; i < sz + cnt_b - 1; ++i) {
        if (s[i - cnt_b] == 'b') --buf;
        if (s[i % sz] == 'b') ++buf;
        cnt = max(cnt, buf);
    }
    cout << cnt_b - cnt << endl;
    return 0;
}