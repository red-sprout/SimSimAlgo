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

using cd = complex<double>;
double PI = acos(-1);

vector<int> bit_reverse(int n) {
    vector<int> ret(n);
    for (int i = 1; i < n; ++i) {
        ret[i] = (ret[i >> 1] >> 1) | ((i & 1) * (n >> 1));
    }
    return ret;
}

void fft(vector<cd> &a, bool inv) {
    int n = a.size();
    vector<int> rev = bit_reverse(n);
    for (int i = 0; i < n; ++i) {
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        double theta = 2 * PI / len * (inv ? 1 : -1);
        cd wn(cos(theta), sin(theta));
        for (int i = 0; i < n; i += len) {
            cd w(1, 0);
            for (int j = 0; j < half; ++j) {
                cd u = a[i + j];
                cd v = w * a[i + j + half];
                a[i + j] = u + v;
                a[i + j + half] = u - v;
                w *= wn;
            }
        }
    }

    if (inv) {
        for (auto &i: a) i /= n;
    }
}

vector<ll> convolution(const vector<ll> &a, const vector<ll> &b) {
    int sz = a.size() + b.size() - 1;
    int n = 1;
    while (n < sz) n <<= 1;

    vector<cd> fa(a.begin(), a.end());
    vector<cd> fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    fft(fa, false);
    fft(fb, false);

    for (int i = 0; i < n; ++i) fa[i] *= fb[i];
    fft(fa, true);
    vector<ll> ret(sz);
    for (int i = 0; i < sz; ++i) ret[i] = llround(fa[i].real());
    return ret;
}

int main() {
    FASTIO;
    int n;
    cin >> n;
    vector<ll> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i];
    for (int i = 0; i < n; ++i) cin >> y[i];

    vector<ll> a = x;
    a.insert(a.end(), x.begin(), x.end());
    reverse(y.begin(), y.end());
    vector<ll> c = convolution(a, y);

    ll ans = 0;
    for (int k = 0; k < n; ++k) {
        ans = max(ans, c[n - 1 + k]);
    }
    cout << ans << '\n';
    return 0;
}
