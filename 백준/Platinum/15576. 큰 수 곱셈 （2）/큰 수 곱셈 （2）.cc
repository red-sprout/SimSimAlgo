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
    vector<ll> a, b;
    string s;
    cin >> s;
    for (int i = s.size() - 1; i >= 0; --i) a.emplace_back(s[i] - '0');
    cin >> s;
    for (int i = s.size() - 1; i >= 0; --i) b.emplace_back(s[i] - '0');

    vector<ll> c = convolution(a, b);
    c.emplace_back(0);
    for (int i = 0; i < c.size() - 1; ++i) {
        c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }

    while (c.size() > 1 && c.back() == 0) c.pop_back();
    for (auto i = c.rbegin(); i != c.rend(); ++i) cout << *i;
    cout << '\n';
    return 0;
}
