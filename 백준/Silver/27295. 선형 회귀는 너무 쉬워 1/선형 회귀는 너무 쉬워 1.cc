#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int n;
ll b, x[100'000], y[100'000];

ll gcd(ll p, ll q) {
    while (q) {
        ll t = p % q;
        p = q;
        q = t;
    }
    return p;
}

string make_fraction(ll p, ll q) {
    ll g = gcd(abs(p), abs(q));
    p /= g;
    q /= g;
    if (q < 0) {
        p = -p;
        q = -q;
    }
    if (q == 1) return to_string(p);
    return to_string(p) + "/" + to_string(q);
}

string solution() {
    ll sum_x = 0, sum_y = 0;
    for (int i = 0; i < n; ++i) {
        sum_x += x[i];
        sum_y += y[i];
    }
    if (!sum_x) return "EZPZ";

    ll p = sum_y - b * n;
    ll q = sum_x;
    return make_fraction(p, q);
}

int main() {
    FASTIO;
    cin >> n >> b;
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
    }
    cout << solution() << '\n';
    return 0;
}