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

int w, h, p, q, t;

int get_pos(int pos, int ref) {
    int ti = t % (2 * ref);
    if (ti > 2 * ref - pos) return ti - (2 * ref - pos);
    if (ti > ref - pos) return 2 * ref - pos - ti;
    return pos + ti;
}

int main() {
    FASTIO;
    cin >> w >> h >> p >> q >> t;
    cout << get_pos(p, w) << ' ' << get_pos(q, h) << endl;
    return 0;
}