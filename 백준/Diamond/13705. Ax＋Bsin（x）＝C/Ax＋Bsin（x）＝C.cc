#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using i128 = __int128_t;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

constexpr ll BASE = 1'000'000'000'000'000'000LL;
constexpr int LEN = 18;
constexpr int CNT = 3;

struct big_decimal {
    vector<ll> val;
    bool neg = false;

    big_decimal(ll n = 0) {
        neg = n < 0;
        i128 x = neg ? -n : n;
        val.resize(CNT);
        while (x) {
            val.emplace_back(x % BASE);
            x /= BASE;
        }
        if (val.size() == CNT) val.emplace_back(0);
    }

    big_decimal(const string &s) {
        string t = s;
        neg = t[0] == '-';
        if (neg) t.erase(0, 1);
        int p = t.find('.');
        string a = t.substr(0, p), b = p == -1 ? "" : t.substr(p + 1);
        b.resize(LEN * CNT, '0');
        t = a + b;
        for (int i = t.size(); i > 0; i -= LEN) {
            int l = max(0, i - LEN);
            val.emplace_back(stoll(t.substr(l, i - l)));
        }
        trim();
    }

    void trim() {
        while (val.size() < CNT + 1) val.emplace_back(0);
        while (val.size() > CNT + 1 && !val.back()) val.pop_back();
        for (ll x: val) if (x) return;
        neg = false;
    }

    big_decimal operator+(const big_decimal &b) const {
        big_decimal a = *this, c = b, ret;
        bool na = a.neg, nc = c.neg;
        a.neg = c.neg = false;
        bool flag = a < c;
        a.neg = na;
        c.neg = nc;
        if (flag) swap(a, c);
        ret.neg = a.neg;
        ret.val.resize(a.val.size());
        ll nxt = 0;
        for (int i = 0; i < a.val.size(); ++i) {
            ll x = a.val[i] + nxt;
            if (i < c.val.size()) x += a.neg == c.neg ? c.val[i] : -c.val[i];
            if (x < 0) {
                x += BASE;
                nxt = -1;
            } else {
                nxt = x / BASE;
                x %= BASE;
            }
            ret.val[i] = x;
        }
        if (nxt) ret.val.emplace_back(nxt);
        ret.trim();
        return ret;
    }

    big_decimal operator-(const big_decimal &b) const {
        big_decimal c = b;
        c.neg = !c.neg;
        return *this + c;
    }

    big_decimal operator*(const big_decimal &b) const {
        big_decimal ret;
        int n = val.size(), m = b.val.size();
        ret.val.resize(n + m);
        for (int i = 0; i < n; ++i) {
            ll nxt = 0;
            for (int j = 0; j < m; ++j) {
                i128 x = ret.val[i + j] + (i128) val[i] * b.val[j] + nxt;
                ret.val[i + j] = x % BASE;
                nxt = x / BASE;
            }
            ret.val[i + m] = nxt;
        }
        ret.val.erase(ret.val.begin(), ret.val.begin() + CNT);
        ret.neg = neg != b.neg;
        ret.trim();
        return ret;
    }

    big_decimal operator/(const big_decimal &b) const {
        big_decimal ret;
        ll d = b.val[CNT], nxt = 0;
        for (int i = val.size() - 1; i >= 0; --i) {
            i128 x = val[i] + (i128) nxt * BASE;
            ret.val[i] = x / d;
            nxt = x % d;
        }
        ret.neg = neg != b.neg;
        ret.trim();
        return ret;
    }

    big_decimal operator%(const big_decimal &b) const {
        big_decimal a = *this, c = b;
        a.neg = c.neg = false;
        vector<big_decimal> v;
        while (!(a < c)) {
            v.emplace_back(c);
            c = c + c;
        }
        for (int i = v.size() - 1; i >= 0; --i) {
            if (!(a < v[i])) a = a - v[i];
        }
        a.neg = neg;
        a.trim();
        return a;
    }

    bool operator<(const big_decimal &b) const {
        if (neg != b.neg) return neg;
        if (val.size() != b.val.size()) {
            return neg ? val.size() > b.val.size() : val.size() < b.val.size();
        }
        for (int i = val.size() - 1; i >= 0; --i) {
            if (val[i] == b.val[i]) continue;
            return neg ? val[i] > b.val[i] : val[i] < b.val[i];
        }
        return false;
    }

    big_decimal round(int n) const {
        if (n >= LEN * CNT) return *this;
        big_decimal ret = *this;
        int p = LEN * CNT - n;
        int k = p / LEN, r = p % LEN;
        ll d = 1;
        while (r--) d *= 10;
        bool flag = d == 1 ? val[k - 1] >= BASE / 2 : val[k] % d >= d / 2;
        for (int i = 0; i < k; ++i) ret.val[i] = 0;
        ret.val[k] = ret.val[k] / d * d;
        if (flag) ret.val[k] += d;
        for (int i = k; i < ret.val.size() && ret.val[i] >= BASE; ++i) {
            ret.val[i] -= BASE;
            if (i + 1 == ret.val.size()) ret.val.emplace_back(0);
            ++ret.val[i + 1];
        }
        ret.trim();
        return ret;
    }

    string to_string(int n = LEN * CNT) const {
        string s = std::to_string(val.back());
        for (int i = val.size() - 2; i >= 0; --i) {
            string t = std::to_string(val[i]);
            s += string(LEN - t.size(), '0') + t;
        }
        int p = s.size() - LEN * CNT;
        s = s.substr(0, p) + (n ? "." + s.substr(p, n) : "");
        if (neg) s = "-" + s;
        return s;
    }
};

const big_decimal pi = big_decimal("3.14159265358979323846264338327950288419716939937510");

big_decimal sin_(big_decimal x) {
    big_decimal p = pi * 2;
    x = x % p;
    if (pi < x) x = x - p;
    if (x + pi < 0) x = x + p;
    big_decimal ret = x, t = x;
    for (int i = 1; i < 100; ++i) {
        t = big_decimal(0) - t * x * x / (2 * i * (2 * i + 1));
        ret = ret + t;
    }
    return ret;
}

int main() {
    FASTIO;
    int aa, bb, cc, t = 100;
    cin >> aa >> bb >> cc;
    big_decimal a = big_decimal(aa), b = big_decimal(bb), c = big_decimal(cc);
    big_decimal l = (c - b) / a, r = (c + b) / a;
    while (t--) {
        big_decimal m = l + (r - l) / 2;
        if (c < a * m + b * sin_(m)) r = m;
        else l = m;
    }
    cout << l.round(6).to_string(6) << '\n';
    return 0;
}
